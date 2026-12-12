# Raspberry Pi Pico Embedded Systems Roadmap

**Stack:** Pure C, Official Pico SDK, CMake, and Ninja

**Target:** RP2040

**Level:** Beginner to Intermediate

## Core Engineering Rules & Bench Safety

> **Safety Warnings**
>
> * **3.3V GPIO Limit:** RP2040 GPIO and ADC pins are **not** 5V tolerant. Never feed a 5V signal directly into a Pico pin. Always measure voltages with your multimeter first.
>
> * **6xAA Pack Warning:** Six fresh AA batteries output \~9V. **Never** connect this directly to Pico `VSYS` (max 5.5V) or 5V modules without a proper voltage regulator.

* **No Arduino / No Mystery Libraries:** Write peripheral drivers directly from datasheets and timing diagrams. Keep the RP2040 Datasheet and Pico SDK PDF open beside your editor.

* **Bench Staples (assumed for every project):** Raspberry Pi Pico, breadboard, jumper wires, resistors, multimeter, and USB cable.

### The 6-Question Sign-Off Rule (Mandatory Before Moving On)

Never consider a project complete just because the demo works. Before advancing, be able to explain:

1. What happens electrically when the circuit operates?

2. Which RP2040 peripheral is responsible?

3. Which registers or hardware blocks are involved?

4. How does your C code interact with that hardware?

5. What is the Pico SDK actually doing under the hood?

6. How would you systematically debug it without guessing?

## Build & Compiler Progression

| Stage | Projects | Workspace Structure | Compiler Flags | 
| ----- | ----- | ----- | ----- | 
| **Stage 1** | Projects 1–3 | Standalone folders (`01-gpio-btn-led/`, `02-74hc595/`, `03-reaction-timer/`), built independently with Ninja | `-Wall -Wextra` (no `-Werror` yet while learning basics) | 
| **Stage 2** | Projects 4–10 | Root CMake workspace with `drivers/` (`STATIC` libs) and `projects/` (`add_subdirectory()`), keeping individual targets buildable via Ninja | `-Wall -Wextra -Werror -Wconversion -Wsign-conversion` (add `-Wshadow` as drivers grow) | 

## Stage 0: Toolchain & Multimeter Setup (Before Project 1)

* Install `arm-none-eabi-gcc`, `cmake`, `ninja`, `git`, `python3`, and a serial monitor (`tio`, `minicom`, PuTTY, or VS Code Serial Monitor).

* Clone `pico-sdk` (run `git submodule update --init`) and export `PICO_SDK_PATH`.

* Verify CLI builds:

  ```
  cmake -B build -G Ninja
  ninja -C build
  
  ```

* Practice BOOTSEL flashing (copying `.uf2` to `RPI-RP2`) and USB CDC `printf()` logs.

* **Multimeter practice:** Measure and sort resistors (220, 330, 1k, 1.5k, 10k ohm), continuity-test breadboard rails and push-button pin pairs, and measure `3V3(OUT)` (\~3.3V) and `VBUS` (\~5.0V) relative to `GND`.

## Project 1: GPIO Fundamentals (Button + LED + SIO Register Peek)

* **Objective:** Control an LED with a tactile button: start with momentary on/off, upgrade to one-press toggle with non-blocking debounce, and log state over USB. Once working via the SDK, replicate LED toggling in a separate test using direct RP2040 SIO registers.

* **Components:** 1x LED, 1x 220–330 ohm resistor, 1x tactile push button.

* **C Concepts:** `main()`, `#include`, `#define`, `<stdint.h>` (`uint8_t`, `uint32_t`), `<stdbool.h>`, `if`/`else`, loops, scope, bitwise operations (`<<`, `|`, `&`, `~`), and pin masks (`1u << PIN`).

* **Embedded Concepts:** Ohm's Law (`V = I * R`) for LED current limiting, GPIO numbers vs. physical header pins, active-low wiring, floating inputs and internal pull-ups, mechanical switch bounce, and Memory-Mapped I/O (SIO block at `0xd0000000`).

* **Pico SDK:** `pico/stdlib.h`, `hardware/gpio.h`, `hardware/structs/sio.h`, `stdio_init_all()`, `gpio_init()`, `gpio_set_dir()`, `gpio_pull_up()`, `gpio_get()`, `gpio_put()`, `time_us_64()`, `sio_hw->gpio_set`, `sio_hw->gpio_clr`, `sio_hw->gpio_in`.

* **CMake:** Standalone `CMakeLists.txt`: `pico_sdk_import.cmake`, `pico_sdk_init()`, `add_executable()`, `target_link_libraries(... pico_stdlib)`, `pico_enable_stdio_usb(1)`, `pico_add_extra_outputs()`, `-Wall -Wextra`.

* **Milestones:**

  - [ ] Calculate the LED resistor and confirm LED/resistor voltage drops with a multimeter.

  - [ ] One press reliably produces one toggle with zero `sleep_ms()` debouncing.

  - [ ] Explain why `sio_hw->gpio_set = (1u << PIN)` is atomic and safe for other pins (and trace `gpio_put()` in the SDK source to verify).

* **Extensions:**

  * Distinguish short press vs. long press (>600 ms) to drive a second LED.

  * Add a 3-LED traffic light `enum` state machine.

## Project 2: 74HC595 Shift Register (8 LEDs -> Single-Digit 7-Segment)

* **Objective:**

  * **Phase A:** Drive 8 independent LEDs through a 74HC595 using 3 GPIOs (Data, Shift Clock, Latch) to display binary counts and one-hot patterns.

  * **Phase B:** Replace the 8 LEDs with a single-digit 7-segment display and build a 0–9 counter controlled by a push button.

* **Components:** TI SN74HC595N (16-pin DIP, powered from Pico `3V3(OUT)`), 8x LEDs, 1x 5161AS single-digit 7-segment display (common-cathode, active-high segments), 8x 220–330 ohm resistors (one per LED/segment), 1x push button.

* **C Concepts:** `uint8_t`, `const` lookup tables (`SEGMENT_MAP[10]`), bit extraction (`(byte >> i) & 1u`), splitting code into `.h`/`.c` with include guards, `static` file-scope helpers.

* **Embedded Concepts:** Reading the TI SN74HC595N datasheet (`SER` pin 14, `SRCLK` pin 11, `RCLK` pin 12, `OE` pin 13 active-low, `SRCLR` pin 10 active-low; rising-edge shift/latch timing), serial-to-parallel I/O expansion, 3.3V logic compatibility (power the SN74HC595N from Pico `3V3(OUT)`), output-drive limits (±35 mA absolute maximum per output and ±70 mA through VCC or GND; neither is a design target) and common-cathode 5161AS segment polarity (active-high).

* **Pico SDK:** `pico/stdlib.h`, `hardware/gpio.h`, `pico/time.h` (`busy_wait_us()`). Bit-bang the 3-wire interface manually—do not use hardware SPI yet.

* **CMake:** Standalone project split into `src/` and `include/`; add both `main.c` and `shift_reg.c` to `add_executable()`; `target_include_directories(... PRIVATE)`; `-Wall -Wextra`.

* **Milestones:**

  - [ ] Display all 8 one-hot patterns and an 8-bit binary counter cleanly.

  - [ ] Explain why the latch clock (`RCLK`) hides intermediate shifted bits.

  - [ ] Keep `shift_reg.h` and `shift_reg.c` completely decoupled from button/counter logic.

* **Extensions:**

  * Add hex characters (`0–9`, `A–F`) and button-hold auto-repeat.

  * Upgrade to a 4-digit 7-segment display using non-blocking time-division multiplexing (>60 Hz) and blanking before latching. Verify per-pin digit sink/source current limits (use higher segment resistors or transistors).

## Project 3: Interrupts & Timers — Reaction Timer

* **Objective:** Build a precision reaction timer: after a random delay, light a signal LED, capture the user's button press via GPIO edge interrupt, and report reaction time (ms/us) over USB serial. Handle false starts and timeouts cleanly.

* **Components:** 1–2x push buttons, 2x LEDs (Wait/Go or Error), 220–330 ohm resistors.

* **C Concepts:** `volatile` (and why `-O2` breaks non-volatile ISR flags), `enum`, `struct`, pointers, function pointer callbacks, wrap-safe unsigned subtraction (`(uint32_t)(now - start)`).

* **Embedded Concepts:** Polling vs. Cortex-M0+ NVIC interrupts, GPIO edge detection, hardware timer alarms, finite state machines (`IDLE -> ARMED -> GO -> RESULT / FAULT`), ISR discipline (fast, no blocking, no `printf`), `volatile` != atomic.

* **Pico SDK:** `hardware/gpio.h` (`gpio_set_irq_enabled_with_callback()`), `hardware/timer.h` / `pico/time.h` (`add_alarm_in_ms()`, `cancel_alarm()`, `time_us_32()`, `time_us_64()`).

* **CMake:** Standalone project with multiple modules (`fsm.c`, `main.c`); target-level warnings (`-Wall -Wextra`).

* **Milestones:**

  - [ ] Draw the complete FSM diagram and verify false-start and timeout paths.

  - [ ] Explain what breaks if `volatile` is removed from ISR-shared flags at `-O2`.

  - [ ] Confirm zero `printf()` calls or blocking delays execute inside any callback.

* **Extensions:**

  * Run a 5-trial session tracking min, max, and average reaction time.

  * Compare interrupt latency vs. main-loop polling jitter.

## Project 4: 12-Bit ADC Sensing & Digital Filtering (Stage 2 Workspace Starts)

* **Objective:**

  * **Phase A:** Read a potentiometer and an LDR (voltage divider) on RP2040 ADC channels, convert raw 12-bit counts to millivolts, suppress noise with integer filters, and drive threshold LEDs.

  * **Phase B:** Swap in the LM35 temperature sensor and water-level sensor (staying within the Pico's 3 external ADC pins: `GP26–GP28`) and stream USB telemetry.

* **Components:** Potentiometer, LDR + 10k ohm resistor, LM35, water-level sensor, 1–2x LEDs.

* **C Concepts:** Fixed-point integer math (tenths of a degree C without floats), explicit narrowing/sign casts, bit-shift EMA filter (`filt += (raw - filt) >> SHIFT`), fixed-size sliding-window moving average, integer clamp/map helpers.

* **Embedded Concepts:** 12-bit SAR ADC (0–4095, `LSB = V_REF / 4096` \~ 0.806 mV), RP2040 external ADC pins (`GP26–GP28`) + internal temp (`ADC4`), `V_REF` calibration with multimeter, resistive dividers, LM35 power/safety (supply >= 4V from `VBUS`; output is 10 mV/deg C -> \~0.25V at 25C; verify with multimeter **before** connecting).

* **Pico SDK:** `hardware/adc.h` (`adc_init()`, `adc_gpio_init()`, `adc_select_input()`, `adc_read()`, `adc_set_temp_sensor_enabled()`).

* **CMake:** Initialize the Stage 2 root workspace (`CMakeLists.txt` + `drivers/` + `projects/`) using `add_subdirectory()` and an `INTERFACE` target enforcing `-Wall -Wextra -Werror -Wconversion -Wsign-conversion`. Link `hardware_adc`; pass measured `V_REF` via `target_compile_definitions()`.

* **Milestones:**

  - [ ] Pico mV readings match your multimeter within a few millivolts.

  - [ ] Compare raw vs. EMA/moving-average output and explain smoothness vs. lag.

  - [ ] Compare Debug (`-Og`) vs. Release (`-O3`) builds and inspect `.map`/`.size` output.

* **Extensions:**

  * Add hysteresis (separate upper/lower thresholds) to prevent LED chatter.

  * Compare RP2040 internal `ADC4` temperature against the external LM35.

## Project 5: Hardware PWM — RGB LED, Servo Actuator & Passive Buzzer

* **Objective:**

  * **Phase A:** Build a gamma-corrected RGB LED dimmer/mixer using hardware PWM (controlled by potentiometer or buttons).

  * **Phase B:** Add SG90 servo angular control (0–180 deg) and passive buzzer musical tones on non-colliding PWM slices.

* **Components:** RGB LED module (check onboard resistors), SG90 servo, passive buzzer, potentiometer, 2x push buttons.

* **C Concepts:** Cost of software-emulated float on Cortex-M0+, `const uint16_t` Flash gamma lookup tables, overflow-safe 32-bit duty/frequency math, hardware handle structs (`pwm_pin_t`).

* **Embedded Concepts:** RP2040 PWM architecture (8 slices x 2 channels A/B sharing `clkdiv` and `wrap`), `f_PWM = f_sys / (clkdiv * (wrap + 1))`, common-anode vs. common-cathode RGB, RC servo protocol (50 Hz / 20 ms period; \~1–2 ms pulse—calibrate SG90 endpoints), servo power awareness (5V supply required; monitor `VBUS`/`3V3` rail sag with multimeter and never assume USB handles heavy/stalled servo loads).

* **Pico SDK:** `hardware/pwm.h` (`pwm_gpio_to_slice_num()`, `pwm_gpio_to_channel()`, `pwm_config_set_clkdiv()`, `pwm_config_set_wrap()`, `pwm_init()`, `pwm_set_gpio_level()`), `hardware/clocks.h` (`clock_get_hz(clk_sys)`).

* **CMake:** Link `hardware_pwm` and `hardware_clocks`; package your reusable PWM helper as a `STATIC` library under `drivers/pwm_out/` with `PUBLIC` include directories.

* **Milestones:**

  - [ ] Calculate `clkdiv` and `wrap` on paper (`wrap <= 65535`) for 50 Hz and 440 Hz.

  - [ ] Map GPIOs so RGB (>= 1 kHz), servo (50 Hz), and buzzer never collide on a PWM slice.

  - [ ] Change duty cycle cleanly without disturbing frequency; achieve smooth LED fading.

* **Extensions:**

  * Add timer-driven smooth servo easing (no instant snapping).

  * Play a non-blocking struct-based melody while the RGB LED breathes.

## Project 6: 4x4 Keypad Access Controller (Incremental Architecture)

* **Objective:** Build a 4-digit PIN controller (Red/Green LEDs + buzzer feedback) in four deliberate engineering stages:

  1. **Stage 1:** Basic main-loop keypad polling (verify matrix wiring).

  2. **Stage 2:** Move scanning into a hardware repeating timer ISR.

  3. **Stage 3:** Add per-key state debouncing (one event per press).

  4. **Stage 4:** Decouple ISR from `main()` via a fixed-size circular ring buffer.

* **Components:** 4x4 matrix keypad, 2x LEDs (Red/Green), passive and/or active buzzer.

* **C Concepts:** `char` arrays, bounded buffers (strict overflow protection), `memcmp()`, structs for ring buffer (`head`/`tail`/`count`), `volatile`, critical sections.

* **Embedded Concepts:** Row-column matrix scanning (drive one row LOW, read pull-up columns), diode-less keypad ghosting, race conditions and atomicity between ISR and main loop, active buzzer (DC fixed tone) vs. passive buzzer (PWM frequency).

* **Pico SDK:** `hardware/timer.h` (`add_repeating_timer_us()`), `hardware/sync.h` (`save_and_disable_interrupts()`, `restore_interrupts()`), `hardware/gpio.h`.

* **CMake:** Build `drivers/keypad/` and `drivers/ringbuf/` as reusable `STATIC` libraries; enable `-Wshadow` alongside strict conversion warnings.

* **Milestones:**

  - [ ] Each of the 4 stages works cleanly before layering the next.

  - [ ] Rapid keypresses never drop events, repeat falsely, or overflow buffers.

  - [ ] Explain why critical sections are needed when modifying shared multi-step ring buffer state.

* **Extensions:**

  * Add a 15-second lockout + siren after 3 failed PIN attempts.

  * Support `*` to clear, `#` to submit, and an inactivity entry timeout.

## Project 7: Bare-Metal Parallel Driver — Custom HD44780 LCD1602 Library

* **Objective:** Write a complete 4-bit parallel HD44780 LCD1602 driver from scratch using only the datasheet. Build a live 2-line sensor dashboard showing LM35 temperature (with a custom degree glyph), LDR light %, and a CGRAM bar graph.

* **Components:** LCD1602, 10k ohm potentiometer (`V0` contrast), LM35, LDR + 10k ohm resistor.

* **C Concepts:** Safe `snprintf()` into fixed buffers, null-terminated string pointers, encapsulation (minimal public `.h` API vs. `static` nibble helpers), upper/lower nibble masking (`(byte >> 4) & 0x0F`).

* **Embedded Concepts:** Safe 5V LCD wiring with 3.3V Pico (power `VDD` from `VBUS` 5V and tie `RW` permanently to `GND` for write-only operation so the LCD never drives 5V onto Pico pins; 3.3V exceeds HD44780 `V_IH` of \~2.2V), parallel timing (`t_AS`, `E` pulse >= 1 us, `t_H`, 37 us / 1.52 ms waits), 4-bit warm-reset sequence (`0x03` x3, `0x02`), DDRAM line offsets (`0x00`, `0x40`), and 5x8 CGRAM custom characters.

* **Pico SDK:** `hardware/gpio.h`, `pico/time.h` (`busy_wait_us()`). Inspect `build/*.map` and `build/*.dis` to verify Flash (`.rodata`/`.text`) vs. SRAM (`.data`/`.bss`) placement.

* **CMake:** Create standalone `drivers/lcd1602/` `STATIC` library; master `PUBLIC` vs. `PRIVATE` visibility in `target_include_directories()` and `target_link_libraries()`.

* **Milestones:**

  - [ ] LCD initializes cleanly 10/10 times including after warm MCU resets.

  - [ ] Map your strobe code directly to HD44780 datasheet timing parameters.

  - [ ] Render at least 2 custom 5x8 CGRAM glyphs.

* **Extensions:**

  * Configure pins via an `lcd_config_t` struct instead of hardcoded `#define`s.

  * Benchmark full-screen updates with `time_us_64()` and only redraw changed characters to eliminate flicker.

## Project 8: Precision Pulse Timing — HC-SR04 Ultrasonic & IR NEC Decoder

* **Objective:** Build two interrupt-driven microsecond capture drivers sequentially, sharing your LCD1602 display:

  * **Phase A:** HC-SR04 ultrasonic distance meter (cm) with timeout recovery.

  * **Phase B:** Raw 32-bit NEC IR remote decoder displaying hex address/command codes and toggling LEDs/buzzer via remote buttons.

* **Components:** HC-SR04 ultrasonic sensor, voltage divider resistors (e.g., 1k + 1.5k ohm or 10k + 10k ohm), IR receiver (+ any TV remote), LCD1602 + 10k pot, LEDs, passive buzzer.

* **C Concepts:** ISR state machines (`IDLE -> LEADER -> DATA -> DONE`), 32-bit bit packing, NEC checksum verification (`(cmd ^ inv_cmd) == 0xFF`), wrap-safe 32-bit time subtraction, explicit error/status enums.

* **Embedded Concepts:** Safe 5V -> 3.3V resistor divider margin on `ECHO` (**do not** cut it close at 3.33V with 1k/2k; use 1k + 1.5k for \~3.0V or 10k + 10k for \~2.5V, well above RP2040 \~2.0V `V_IH`, and verify with your multimeter first), ultrasonic time-of-flight (`distance_cm = pulse_us / 58`), missing-echo timeouts, NEC pulse-distance encoding (9 ms + 4.5 ms leader, \~1.125 ms vs. \~2.25 ms bits, repeat frames).

* **Pico SDK:** `hardware/gpio.h` (central `gpio_set_irq_callback()` dispatching multiple pins on `RISE | FALL` edges), `time_us_32()`. Optional: PWM B-channel pulse capture.

* **CMake:** Add `drivers/hcsr04/` and `drivers/ir_nec/`; add a debug toggle via `option(ENABLE_IR_RAW_LOG "..." OFF)` + `target_compile_definitions()`; reuse `drivers/lcd1602/`.

* **Milestones:**

  - [ ] Explain why RP2040 shares one GPIO IRQ callback per core and dispatch by pin cleanly.

  - [ ] Aiming the ultrasonic sensor into open space times out without blocking IR decoding or LCD updates.

  - [ ] Verify captured HC-SR04 readings against a ruler and validate real NEC remote checksums.

* **Extensions:**

  * Apply a median-of-5 filter to reject ultrasonic acoustic outliers.

  * Add an IR-toggled parking sensor mode (buzzer beep rate scales with range).

## Project 9: Standalone Hardware SPI Driver — MFRC522 (RC522) RFID Reader

* **Objective:** Master hardware SPI independently before capstone integration. Write your own MFRC522 register and card-detection driver from the NXP datasheet: verify SPI comms via `VersionReg`, detect ISO14443A cards/keytags, extract their 4-byte UID, and check against an in-RAM allow-list with LED feedback.

* **Components:** RC522 RFID module, RFID card and keytag (3.3V power and logic **only**), 2x LEDs.

* **C Concepts:** Byte buffers, pointer passing, register bitmasks, struct-based driver state (`mfrc522_t`), strict bounds checking, clear error codes (`status_t`).

* **Embedded Concepts:** Hardware SPI bus (`SCK`, `TX`/`MOSI`, `RX`/`MISO`, active-low `CS`), SPI Modes 0–3 (`CPOL`/`CPHA`—MFRC522 uses Mode 0), RP2040 `GPIO_FUNC_SPI` pin muxing (`spi0` vs. `spi1`), manual `CS` control for multi-byte transactions, MFRC522 SPI address framing (bit 7 = R/W, bits 6..1 = addr, bit 0 = 0), soft reset, 13.56 MHz antenna enable (`TxControlReg`), 64-byte FIFO for `REQA` (`0x26`) and Anticollision (`0x93 0x20`). Note: raw UID matching is identification, not cryptographic security.

* **Pico SDK:** `hardware/spi.h` (`spi_init()`, `spi_set_format()`, `spi_write_read_blocking()`), `gpio_set_function(pin, GPIO_FUNC_SPI)`, manual GPIO for `CS` and `RST`.

* **CMake:** Build `drivers/mfrc522/` as a standalone `STATIC` library linked to `hardware_spi`; add a post-build `add_custom_command()` running `arm-none-eabi-size` to print `.text`, `.data`, and `.bss` on every build.

* **Milestones:**

  - [ ] Identify valid `SPI0`/`SPI1` pins from the RP2040 pinout without guessing.

  - [ ] `VersionReg` (`0x37`) consistently reads `0x91` or `0x92` on every boot.

  - [ ] Reliably read and distinguish both your RFID card and keytag UIDs with zero hangs if a card is pulled away mid-transfer.

* **Extensions:**

  * Log card-present / card-removed transitions without spamming USB serial.

  * Read a data block from the card after selecting it (ISO14443A `SELECT`).

## Project 10 (Capstone): Smart Access Controller (Incremental Integration)

* **Objective:** Integrate your reusable driver libraries into a production-structured Smart Access Controller in clean phases:

  * **Phase 1 (Core):** MFRC522 RFID + 4x4 Keypad PIN + LCD1602 UI + LED/buzzer feedback + USB event logging via an event ring buffer and FSM.

  * **Phase 2 (Actuation):** Add SG90 servo deadbolt with proper 5V power checks.

  * **Phase 3 (Reliability):** Add RP2040 Hardware Watchdog supervision.

* **Components:** RC522 + card/keytag, 4x4 keypad, LCD1602 + 10k pot, 2x LEDs, passive buzzer, SG90 servo (\~23 GPIOs total, fitting cleanly within the Pico's 26 GPIOs).

* **C Concepts:** Layered architecture (drivers -> unified `event_t` tagged union + ring buffer -> application FSM: `LOCKED`, `PIN_ENTRY`, `UNLOCKED`, `LOCKOUT`), static allocation only (no `malloc`), defensive bounds/state validation, `_Static_assert()`.

* **Embedded Concepts:** Full-chip pin-budget planning (avoiding SPI/PWM/GPIO conflicts), power-rail budgeting, non-blocking cooperative scheduling across 5+ peripherals, Hardware Watchdog Timer (detecting firmware hangs and logging safe reboot).

* **Pico SDK:** Reused driver libs (`mfrc522`, `keypad`, `lcd1602`, `pwm_out`, `ringbuf`) + `hardware/watchdog.h` (`watchdog_enable()`, `watchdog_update()`, `watchdog_caused_reboot()`).

* **CMake:** Complete workspace build: root `INTERFACE` warning target, version string injection (`FW_VERSION_STR`), modular driver linking, and post-build Flash/RAM size reporting.

* **Milestones:**

  - [ ] Authenticate via either RFID tag or 4-digit PIN with zero blocking delays and responsive LCD/buzzer/servo feedback.

  - [ ] Pin map and power budget documented cleanly before wiring.

  - [ ] Inject a test `while(1){}` freeze and confirm Watchdog recovery logging via `watchdog_caused_reboot()`.

* **Extensions (Add One at a Time After Phase 3 Is Rock-Solid):**

  * **Persistent QSPI Flash Storage:** Store enrolled UIDs/PINs with a magic header + CRC-16 in the last 4 KB Flash sector using `pico/flash.h` (`flash_safe_execute()` coordinates interrupts/multicore safely).

  * **Fire-Safety Override:** Add a flame sensor (and/or relay) on a spare GPIO as a highest-priority interrupt that immediately unlocks and sounds the alarm.

  * **Dual-Core (`pico/multicore.h`):** Offload LCD + buzzer audio to Core 1 via the inter-core FIFO.

## Post-Roadmap Extensions (Use the Rest of Your Kit)

Once Projects 1–10 are complete, tackle these as focused mini-projects:

* **MAX7219 8x8 Matrix & PS2 Joystick Game:** Hardware SPI bit-packed framebuffer (`uint8_t fb[8]`). *Note:* MAX7219 datasheet specifies `V_IH >= 3.5V` at 5V supply; verify logic margins or use a logic-level shifter before blaming your driver.

* **Motor Control & Inductive Safety:** 28BYJ-48 stepper (ULN2003 half-step ramping via timer alarms) + 5V DC motor via relay + E-stop interlock. Study flyback diodes and regulated external motor supplies (never raw 9V 6xAA into 5V).

* **RP2040 Superpowers:** PIO state machines (`.pio` + `pico_generate_pio_header()`), DMA transfers (ADC/SPI without CPU), and SWD hardware debugging (OpenOCD/GDB).

## Official References

* [RP2040 Datasheet](https://datasheets.raspberrypi.com/rp2040/rp2040-datasheet.pdf)

* [Raspberry Pi Pico Datasheet](https://datasheets.raspberrypi.com/pico/pico-datasheet.pdf)

* [Pico C/C++ SDK Documentation](https://www.raspberrypi.com/documentation/microcontrollers/c_sdk.html)

* [Pico SDK API Reference](https://www.raspberrypi.com/documentation/pico-sdk/)

* [Official Pico Examples (GitHub)](https://github.com/raspberrypi/pico-examples)

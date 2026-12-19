#ifndef SHIFT_REG_H
#define SHIFT_REG_H

#include <stdint.h>

#define DATA  2
#define LATCH 3
#define CLOCK 4

void shift_init(void);
void shift_reg_write_byte(uint8_t bytes);

#endif

#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>

#define BIT(x) (1UL << (x))

#define BITS(n, x) ((uint32_t)(n) << (x))

#define SET_BIT(REG, BIT) ((REG) |= (BIT))

#define CLEAR_BIT(REG, BIT) ((REG) &= ~(BIT))

#define READ_BIT(REG, BIT) ((REG) & (BIT))

#define MODIFY_REG(REG, MASK, VAL)                                             \
  ((REG) = (((REG) & ~(MASK)) | ((VAL) & (MASK))))

#define PIN(bank, num) (((uint32_t)((bank) - 'A') << 8) | (num))

#define PINNO(pin) (pin & 255)

#define PINBANK(pin) ((pin >> 8) & 0xFF)

enum { HIGH = 1, LOW = 0 };


char *itoa(int32_t value, char *buf, uint8_t base);


#endif // !UTILS_H

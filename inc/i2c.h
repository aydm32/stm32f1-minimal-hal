#ifndef I2C_H
#define I2C_H

#include "utils.h"
#include <stdint.h>

typedef struct {
  volatile uint32_t CR1;
  volatile uint32_t CR2;
  volatile uint32_t OAR1;
  volatile uint32_t OAR2;
  volatile uint32_t DR;
  volatile uint32_t SR1;
  volatile uint32_t SR2;
  volatile uint32_t CCR;
  volatile uint32_t TRISE;
} I2Cx_t;

#define I2C2 ((I2Cx_t*)0x40005800UL)
#define I2C1 ((I2Cx_t*)0x40005400UL)

#define I2C_CR1_PE BIT(0)
#define I2C_CR1_START BIT(9)
#define I2C_CR1_STOP  BIT(8)
#define I2C_SR1_SB BIT(0)
#define I2C_SR1_ADDR BIT(1)
#define I2C_SR1_TXE BIT(7)
#define I2C_SR1_BTF BIT(2)
#define I2C_SR1_AF BIT(10)
#define I2C_SR1_RXNE BIT(6)
#define I2C_CR1_ACK BIT(10)
#define I2C_CR1_SWRST  BIT(15)

void i2c1_init(void);
void i2c1_deinit(void);

void i2c1_write_reg(uint8_t dev, uint8_t reg, const uint8_t* data, uint16_t len);
void i2c1_read_reg(uint8_t dev, uint8_t reg, uint8_t* data, uint16_t len);


#endif // I2C_H

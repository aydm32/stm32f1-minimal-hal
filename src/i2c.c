#include "i2c.h"
#include "rcc.h"
#include "gpio.h"


// NOTE: The default pins for wiring:
// PB6 ->  I2C1_SCL  , PB7 -> I2C1_SDA
// PB10 ->  I2C2_SCL  , PB11 -> I2C2_SDA

#define I2C1_PCLK_HZ   36000000UL // APB1 clock (72 MHz AHB / 2, from rcc_init)
#define I2C_TARGET_HZ  100000UL // 100 KHz for I2C standard mode

void i2c1_init(void)
{
  // 1. Enable clock for I2C1 and IOPB
  SET_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPB);
  SET_BIT(RCC->APB1ENR, RCC_APB1ENR_I2C1); 
 
  // 2. Configure pins SDA, SCL
  gpio_set_mode(PIN('B', 6), GPIO_CNF_OUT_AFOD, GPIO_MODE_OUT_50MHZ);
  gpio_set_mode(PIN('B', 7), GPIO_CNF_OUT_AFOD,GPIO_MODE_OUT_50MHZ);

  // 3. Disable I2C peripheral (safety)
  CLEAR_BIT(I2C1->CR1, I2C_CR1_PE);

  // 4. Configure clock for I2C1 (standard mode at least 2MHz)
  MODIFY_REG(I2C1->CR2, 0x3F, I2C1_PCLK_HZ / 1000000UL); 
  MODIFY_REG(I2C1->CCR, 0xFFF,I2C1_PCLK_HZ / (2UL * I2C_TARGET_HZ)); // 0xB4
  MODIFY_REG(I2C1->TRISE, 0x3F,36U + 1U);

  // 5. Enable I2C peripheral
  SET_BIT(I2C1->CR1, I2C_CR1_PE);
}



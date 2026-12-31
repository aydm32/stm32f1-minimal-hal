#include "i2c.h"
#include "rcc.h"
#include "gpio.h"


// NOTE: The default pins for wiring:
// PB6 ->  I2C1_SCL  , PB7 -> I2C1_SDA
// PB10 ->  I2C2_SCL  , PB11 -> I2C2_SDA


#if defined(SIM)
  #define I2C1_PCLK_HZ   8000000UL   // no APB1 prescaler in simulation
#else
  #define I2C1_PCLK_HZ   36000000UL   // 72 MHz AHB / 2, set by rcc_init
#endif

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

void i2c1_write_reg(uint8_t dev, uint8_t reg, const uint8_t *data, uint16_t len)
{
  // 1. Generate the start condition
  SET_BIT(I2C1->CR1, I2C_CR1_START);

  // 2. Send the slave address
  while(!(I2C1->SR1 & I2C_SR1_SB));
  I2C1->DR = dev << 1;  // LSB reset

  // 3. Send the register address
  while(!(I2C1->SR1 & I2C_SR1_ADDR))
  {
    if(I2C1->SR1 & I2C_SR1_AF)
    {
    CLEAR_BIT(I2C1->SR1, I2C_SR1_AF);
    SET_BIT(I2C1->CR1, I2C_CR1_STOP);
      return;
    }
  }
   
  (void)I2C1->SR1;
  (void)I2C1->SR2;
  I2C1->DR = reg;
  
  // 4. Send the data bytes
for(uint16_t i = 0; i < len; i++)
  {
    while(!(I2C1->SR1 & I2C_SR1_TXE));
    I2C1->DR = data[i];
  }
  
  // 5. Generate the stop condition
  while(!(I2C1->SR1 & I2C_SR1_BTF));
  SET_BIT(I2C1->CR1, I2C_CR1_STOP);
}

void i2c1_read_reg(uint8_t dev, uint8_t reg, uint8_t *data, uint16_t len)
{

if(len == 0) return;

 // 1. Start condition 
 SET_BIT(I2C1->CR1, I2C_CR1_START);


 // 2. Send slave address 
  while(!(I2C1->SR1 & I2C_SR1_SB));
  I2C1->DR = (uint8_t)(dev << 1);

 // 3. Send the register address 
  while(!(I2C1->SR1 & I2C_SR1_ADDR))
  {
    if(I2C1->SR1 & I2C_SR1_AF)
    {
    CLEAR_BIT(I2C1->SR1, I2C_SR1_AF);
    SET_BIT(I2C1->CR1, I2C_CR1_STOP);
      return;
    }
  }
 
 (void)I2C1->SR1;
 (void)I2C1->SR2;
 I2C1->DR = reg;

 while (!(I2C1->SR1 & I2C_SR1_TXE)) ;
 while (!(I2C1->SR1 & I2C_SR1_BTF)) ;

 // 4. Repeated START
 SET_BIT(I2C1->CR1, I2C_CR1_START);
 while (!(I2C1->SR1 & I2C_SR1_SB)) ;
 I2C1->DR = (uint8_t)((dev << 1) | 1U); 

 while (!(I2C1->SR1 & I2C_SR1_ADDR))
  {
    if (I2C1->SR1 & I2C_SR1_AF) {
        CLEAR_BIT(I2C1->SR1, I2C_SR1_AF);
        SET_BIT(I2C1->CR1, I2C_CR1_STOP);
        return;
    }
  };

 (void)I2C1->SR1;
 (void)I2C1->SR2;

// 5. Enable ACK for the burst
  SET_BIT(I2C1->CR1, I2C_CR1_ACK);

  for (uint16_t i = 0; i < len; i++) {

    if (i == len - 1) {
      CLEAR_BIT(I2C1->CR1, I2C_CR1_ACK);
      SET_BIT(I2C1->CR1, I2C_CR1_STOP);
    }

    while(!(I2C1->SR1 & I2C_SR1_RXNE));
    data[i] = (uint8_t)I2C1->DR;
}

}

void i2c1_deinit(void)
{
   // 1. STOP condition  
    SET_BIT(I2C1->CR1, I2C_CR1_STOP);
    for (volatile uint32_t i = 0; i < 100; i++) ;

    // 2. Disable the peripheral 
    CLEAR_BIT(I2C1->CR1, I2C_CR1_PE);

    // 3. Software reset 
    SET_BIT(I2C1->CR1, I2C_CR1_SWRST);
    CLEAR_BIT(I2C1->CR1, I2C_CR1_SWRST);
}



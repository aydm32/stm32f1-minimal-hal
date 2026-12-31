#include "gpio.h"
#include "utils.h"
#include "rcc.h"
#include "uart.h"
#include "i2c.h"

#define ICM_ADDR 0x68  // 7-bit address (AP_AD0 low)


static void delay(volatile uint32_t n)
{
  while (n--) {
    __asm__ volatile("nop");
  }
}

int main(void)
{
    if (rcc_init() != RCC_OK) while (1);

    gpio_set_mode(PIN('C', 13), GPIO_CNF_OUT_PP, GPIO_MODE_OUT_2MHZ);
    uart1_init(115200);
    i2c1_init();

    uart1_send_string("\r\nICM-42688-P test\r\n");

    // 1. Check WHO_AM_I (0x75) – expected value is 0x47
    uint8_t who = 0;
    i2c1_read_reg(ICM_ADDR, 0x75, &who, 1);
    uart1_send_string("WHO_AM_I: 0x");
    uart1_send_hex_byte(who);
    uart1_send_string("\r\n");

    if (who != 0x47) {
        uart1_send_string("ERROR: Wrong device ID!\r\n");
        while (1);
    }

    // 2. Select Bank 0 (REG_BANK_SEL = 0x76)
    uint8_t bank0 = 0x00;
    i2c1_write_reg(ICM_ADDR, 0x76, &bank0, 1);

    // 3. Wake up the sensor (PWR_MGMT0 = 0x4E, write 0x00)
    uint8_t pwr = 0x00;
    i2c1_write_reg(ICM_ADDR, 0x4E, &pwr, 1);

    // 4. Read 6 bytes of accelerometer data (starting at 0x1F)
    uint8_t accel_raw[6];
    i2c1_read_reg(ICM_ADDR, 0x1F, accel_raw, 6);

    // Combine high and low bytes (big-endian)
    int16_t ax = (int16_t)((accel_raw[0] << 8) | accel_raw[1]);
    int16_t ay = (int16_t)((accel_raw[2] << 8) | accel_raw[3]);
    int16_t az = (int16_t)((accel_raw[4] << 8) | accel_raw[5]);

   char buf[16];

    uart1_send_string("Accel X: "); uart1_send_string(itoa(ax,buf,10)); // You'll need a simple itoa
    uart1_send_string(" Y: "); uart1_send_string(itoa(ay,buf,10));
    uart1_send_string(" Z: "); uart1_send_string(itoa(az,buf,10));
    uart1_send_string("\r\n");

    while (1) {
        gpio_toggle(PIN('C', 13));
        delay(2000000);
    }
}

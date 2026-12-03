#include "gpio.h"
#include "utils.h"
#include "rcc.h"
#include "uart.h"

static void delay(volatile uint32_t n)
{
  while (n--) {
    __asm__ volatile("nop");
  }
}


int main(void)
{
if (rcc_init() != RCC_OK)
    while(1); 

  gpio_set_mode(PIN('C', 13), GPIO_CNF_OUT_PP, GPIO_MODE_OUT_2MHZ);
  uart1_init(115200);
  while (1)
    {
      gpio_toggle(PIN('C', 13));
      uart1_send_string((gpio_read(PIN('C',13)) == HIGH) ? ("LED~> OFF\n") : ("LED~> ON\n"));
      delay(10000000);
    }
}

#include "gpio.h"
#include "utils.h"
#include "rcc.h"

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
  while (1)
    {
      gpio_toggle(PIN('C', 13));
      delay(20000000);
    }
}

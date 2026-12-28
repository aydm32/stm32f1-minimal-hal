#ifndef NVIC_H
#define NVIC_H

#include <stdint.h>


#define NVIC_ISER ((volatile uint32_t*)0xE000E100UL) // Interrupt set-enable registers
#define NVIC_ICER ((volatile uint32_t*)0xE000E180UL) // Interrupt clear-enable registers
#define NVIC_ISPR ((volatile uint32_t*)0xE000E200UL) // Interrupt set-pending registers
#define NVIC_ICPR ((volatile uint32_t*)0xE000E280UL) // Interrupt clear-pending registers
#define NVIC_IPR  ((volatile uint8_t*)0xE000E400UL) // Interrupt priority registers

typedef enum
{
  TIM2_IRQn = 28,
  I2C1_EV_IRQn = 31, 
  I2C1_ER_IRQn = 32,
  USART1_IRQn = 37,
} IRQn_t;

static inline void nvic_enable(IRQn_t irq) {
  NVIC_ISER[irq >> 5] = 1UL << (irq & 0x1F);
}
static inline void nvic_disable(IRQn_t irq)
{
  NVIC_ICER[irq >> 5] = 1UL << (irq & 0x1F);
}
static inline void nvic_set_pending(IRQn_t irq)
{
  NVIC_ISPR[irq >> 5] = 1UL << (irq & 0x1F);
}

static inline void nvic_clear_pending(IRQn_t irq)
{
  NVIC_ICPR[irq >> 5] = 1UL << (irq & 0x1F);
}

static inline void nvic_set_priority(IRQn_t irq, uint8_t priority)
{
  NVIC_IPR[irq] = (uint8_t)(priority << 4);
}


#endif /* ifndef NVIC_H */

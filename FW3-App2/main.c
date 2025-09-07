#include "main.h"
typedef enum
{
	GREEN_LED = 12,
	ORANGE_LED,
	RED_LED,
	BLUE_LED
} led_t;

typedef enum
{
	OFF_LED,
	ON_LED
} led_state_t;
void leds_init()
{
	//enable clock for GPIOD
	__HAL_RCC_GPIOD_CLK_ENABLE();
	uint32_t* GPIOD_MODER = (uint32_t*)(0x40020C00 + 0x00);
	*GPIOD_MODER &= ~(0b11 << 24);
	*GPIOD_MODER |= (0b01 << 24);

	*GPIOD_MODER &= ~(0b11 << 26);
	*GPIOD_MODER |= (0b01 << 26);

	*GPIOD_MODER &= ~(0b11 << 28);
	*GPIOD_MODER |= (0b01 << 28);

	*GPIOD_MODER &= ~(0b11 << 30);
	*GPIOD_MODER |= (0b01 << 30);
}

void led_ctrl(int led_num, int onoff)
{
#if 0
	uint32_t* GPIOD_ODR = (uint32_t*)(0x40020C00 + 0x14);
	if (onoff) {
		*GPIOD_ODR |= (1 << 12);
	} else {
		*GPIOD_ODR &= ~(1<<12);
	}
#else
	uint32_t* GPIOD_BSRR = (uint32_t*)(0x40020C00 + 0x18);
	if (onoff) {
		*GPIOD_BSRR |= (1 << led_num);
	} else
	{
		*GPIOD_BSRR |= (1 << (led_num + 16));
	}
#endif
}

int main()
{
	HAL_Init();
	leds_init();
	while(1)
	{
		led_ctrl(GREEN_LED, ON_LED);
		HAL_Delay(1000);
		led_ctrl(GREEN_LED, OFF_LED);
		HAL_Delay(1000);
	}
	return 0;
}

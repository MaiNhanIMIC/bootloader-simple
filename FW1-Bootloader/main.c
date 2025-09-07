#include "main.h"

void button_init()
{
	__HAL_RCC_GPIOA_CLK_ENABLE();
}

int button_get_state()
{
	uint32_t* GPIOA_IDR = (uint32_t*)(0x40020000 + 0x10);
	return ((*GPIOA_IDR >> 0) & 0b1);
}

int main()
{
	HAL_Init();
	button_init();
	void (*pf)();
	uint32_t* handler_in_vttb = 0;
	uint32_t handler_addr;
	if(button_get_state() == 1)
	{
		// jump to app1 to execute
		handler_in_vttb = (uint32_t*)(0x08008000 + 4);
	}
	else
	{
		// jump to app2 to execute
		handler_in_vttb = (uint32_t*)(0x08010000 + 4);
	}
	handler_addr = *handler_in_vttb;
	pf = (void (*)())handler_addr;
	pf();
	while(1)
	{

	}
	return 0;
}

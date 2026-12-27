#include "LED_TK.h"
#include "main.h"
#include "cmsis_os.h"
#include "task_common.h"

void StartLEDTask(void *argument)
{
	while(1)
	{
		if(g_mode==0)
		{
			HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_15);
			osDelay(500);
		}
		else if(g_mode==1)
		{
			HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_SET);
			osDelay(10);
		}
		else if(g_mode==2)
		{
			HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_15);
			osDelay(100);
		}
	}
}
	
	






































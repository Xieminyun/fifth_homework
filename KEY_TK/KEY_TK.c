#include "KEY_TK.h"
#include "main.h"
#include "cmsis_os2.h"
#include "task_common.h"
#include "adc.h" 
volatile uint8_t g_mode=0;//0±íÊ¾¹éÖÐ
volatile uint8_t g_manual_angle = 0;


void StartKEYTask(void *argument)
{
	uint8_t cnt=0;
	GPIO_PinState last_key=GPIO_PIN_SET;
	while(1)
	{
		GPIO_PinState key=HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_13);
		if(key==last_key)
		{
			cnt=0;
		}
		else
		{
			cnt++;
			if(cnt>=3)
			{
				last_key=key;
				cnt=0;
				if(last_key==GPIO_PIN_RESET)
				{
					g_mode = (g_mode + 1) % 3; 
				}
			}
		}
        HAL_ADC_Start(&hadc1);
        if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
        {
            uint32_t val = HAL_ADC_GetValue(&hadc1);        
            g_manual_angle = (uint8_t)(val * 180 / 4095);  
        }
		osDelay(10);
	}
}

























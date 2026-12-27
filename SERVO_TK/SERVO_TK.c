#include "SERVO_TK.h"
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "task_common.h"
static uint32_t angle_to_ccr(uint8_t angle)
{
    if (angle > 180) angle = 180;              
    return 500 + (uint32_t)angle * 2000 / 180; 
}


void StartSERVOTask(void *argument)
{
		uint8_t target_angle;
    uint32_t tick;

    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);  
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 1500);  
    tick = osKernelGetTickCount();             
    while(1)
    {
        if(g_mode == 0) 
				{
					target_angle = 90; 
				}					
        else if(g_mode == 1)
				{
					target_angle = g_manual_angle; 
				}
        else
				{					
					target_angle = g_uart_angle; 
				}					
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, angle_to_ccr(target_angle));
        tick += 20;                            
        osDelayUntil(tick);                    
    }
}
	























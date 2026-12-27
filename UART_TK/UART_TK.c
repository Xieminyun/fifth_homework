#include "UART_TK.h"
#include "main.h"
#include "usart.h"          
#include "CRCs.h"          
#include "cmsis_os2.h"     
#include "task_common.h"   
#include "FreeRTOS.h"
#include "task.h"           


volatile uint8_t g_uart_angle = 0;
static uint8_t rx_buf[3];                
static TaskHandle_t uartTaskHandle;      

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    BaseType_t flag = pdFALSE;
    if (huart->Instance == USART1)
    {
        HAL_UART_Receive_IT(&huart1, rx_buf, 3);        
        vTaskNotifyGiveFromISR(uartTaskHandle, &flag);
        portYIELD_FROM_ISR(flag);                     
    }
}

void StartUARTTask(void *argument)  
{
    uartTaskHandle = osThreadGetId(); 
    HAL_UART_Receive_IT(&huart1, rx_buf, 3);  
    while(1)
    {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);  
        if (rx_buf[0] == 0xA5)
        {
            uint8_t my_crc = Get_CRC8_Check_Sum_UI(rx_buf, 2, 0x00);
            if (my_crc == rx_buf[2])
            {
                uint8_t angle = rx_buf[1];
                if (angle > 180)
								{
									angle = 180;  
								}
                g_uart_angle = angle;
                HAL_UART_Transmit(&huart1, rx_buf, 3, 100); 
            }
        }
    }
}















































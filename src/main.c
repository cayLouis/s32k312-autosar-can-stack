/*******************************************************************************
 *                                                                             *
 * FreeRTOS sample application for RTD on S32 platforms                        *
 *                                                                             *
 * Copyright 2024-2025 NXP                                                     *
 * NXP Confidential and Proprietary.                                           *
 * This software is owned or controlled by NXP and may only be used strictly   *
 * in accordance with the applicable license terms.  By expressly accepting    *
 * such terms or by downloading, installing, activating and/or otherwise using *
 * the software, you are agreeing that you have read, and that you agree to    *
 * comply with and are bound by, such license terms.  If you do not agree to   *
 * be bound by the applicable license terms, then you may not retain,          *
 * install, activate or otherwise use the software.                            *
 *                                                                             *
 ******************************************************************************/

/* Including necessary configuration files. */
#include "Clock_Ip.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "Siul2_Port_Ip.h"
#include "Siul2_Dio_Ip.h"
#include "IntCtrl_Ip.h"
#include "Can.h"
#include "Com.h"

#define main_TASK_PRIORITY                ( tskIDLE_PRIORITY + 2 )

//SemaphoreHandle_t sem_handle;
volatile BaseType_t testResult = 0x33U;


void OsTask_5ms(void *pvParameter)
{
	for (;;)
	{
		// 1、先处理接收
		Can_MainFunction_Read();

		// 2、再处理发送
		Can_MainFunction_Write();
	}
}

/**
* @brief        SendTask is used to give the semaphore
* @details      SendTask give the semaphore every 1 second
*/
void SendTask( void *pvParameters )
{
    (void)pvParameters;
    BaseType_t operation_status;

    for( ;; )
    {
        configASSERT(operation_status == pdPASS);
        /* Not very exciting - just delay... */
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

/**
* @brief        ReceiveTask get the semaphore and toggle pins
* @details      ReceiveTask try to get the semaphore with portMAX_DELAY timeout,
*               After receiving the semaphore successfully, the led will be toggle
*               LED_PIN <-> PTA0
*/
void ReceiveTask( void *pvParameters )
{
    (void)pvParameters;
    BaseType_t operation_status;
    BaseType_t count = 0;

    for( ;; )
    {
        configASSERT(operation_status == pdPASS);
        Siul2_Dio_Ip_TogglePins(LED_PORT, (1 << LED_PIN));
        if(count++ > 10)
        {
            testResult = 0x5AU;
        }
    }
}

/**
* @brief        Main function of the example
* @details      Initializes the used drivers and uses 1 binary Semaphore and
*               2 tasks to toggle a LED
*/
int main(void)
{
    /* Initialize Clock */
    Clock_Ip_StatusType Status_Init_Clock = CLOCK_IP_ERROR;
    Status_Init_Clock = Clock_Ip_Init(Clock_Ip_aClockConfig);

    if (Status_Init_Clock != CLOCK_IP_SUCCESS)
    {
        while(1); /* Error during initialization. */
    }

    /* Initialize all pins using the Port driver */
    Siul2_Port_Ip_PortStatusType Status_Init_Port = SIUL2_PORT_ERROR;
    Status_Init_Port = Siul2_Port_Ip_Init(NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals, g_pin_mux_InitConfigArr_PortContainer_0_BOARD_InitPeripherals);

    if(Status_Init_Port != SIUL2_PORT_SUCCESS)
    {
        while(1); /* Error during initialization. */
    }

    // 初始化工作
    Can_Init();
    Com_Init();

//    vSemaphoreCreateBinary(sem_handle);
    xTaskCreate( SendTask   , ( const char * const ) "SendTask", configMINIMAL_STACK_SIZE, (void*)0, main_TASK_PRIORITY, NULL );
    xTaskCreate( ReceiveTask, ( const char * const ) "RecTask" , configMINIMAL_STACK_SIZE, (void*)0, main_TASK_PRIORITY + 1, NULL );
    vTaskStartScheduler();

    for( ;; );

    return 0;
}

/** @} */

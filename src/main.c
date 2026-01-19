/*==================================================================================================
* Project : RTD AUTOSAR 4.7
* Platform : CORTEXM
* Peripheral : S32K14X
* Dependencies : none
*
* Autosar Version : 4.7.0
* Autosar Revision : ASR_REL_4_7_REV_0000
* Autosar Conf.Variant :
* SW Version : 3.0.0
* Build Version : S32K1_RTD_3_0_0_QLP02_D2505_ASR_REL_4_7_REV_0000_20250530
*
* Copyright 2020-2025 NXP
*
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be 
*   used strictly in accordance with the applicable license terms.  By expressly 
*   accepting such terms or by downloading, installing, activating and/or otherwise 
*   using the software, you are agreeing that you have read, and that you agree to 
*   comply with and are bound by, such license terms.  If you do not agree to be 
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
==================================================================================================*/

/**
*   @file main.c
*
*   @addtogroup main_module main module documentation
*   @{
*/

/* Including necessary configuration files. */
#include "Mcal.h"
#include "Lpuart_Uart_Ip.h"
#include "Lpuart_Uart_Ip_Irq.h"
#include "string.h"
#include "Clock_Ip.h"
#include "IntCtrl_Ip.h"
#include "Port_Ci_Port_Ip.h"
#include "Port_Ci_Port_Ip_Cfg.h"
#include "Gpio_Dio_Ip.h"

volatile int exit_code = 0;
/* User includes */



/* Welcome messages displayed at the console */
#define WELCOME_MSG_1 "Hello GK7979 , This message is sent via Uart!\r\n"
#define WELCOME_MSG_2 "Have a nice day!\r\n"

/* Error message displayed at the console, in case data is received erroneously */
#define ERROR_MSG "An error occurred! The application will stop!\r\n"

/* Length of the message to be received from the console */
#define MSG_LEN  50U

/* Define channel */
#define UART_LPUART_INTERNAL_CHANNEL  0
#define UART_FLEXIO_RX_CHANNEL  0
#define UART_FLEXIO_TX_CHANNEL  1




/* Define enum which module is receiver */
typedef enum
{
    LPUART_RECEIVER = 0,
    FLEXIO_RECEIVER = 1

} Receiver_Module_Type;

boolean User_Str_Cmp(const uint8 * pBuffer1, const uint8 * pBuffer2, const uint32 length)
{
    uint32 idx = 0;
    for (idx = 0; idx < length; idx++)
    {
        if(pBuffer1[idx] != pBuffer2[idx])
        {
            return FALSE;
        }
    }
    return TRUE;
}

boolean Send_Data(Receiver_Module_Type receiver, const uint8* pBuffer, uint32 length)
{
    volatile Lpuart_Uart_Ip_StatusType lpuartStatus = LPUART_UART_IP_STATUS_ERROR;
 //   volatile Flexio_Uart_Ip_StatusType flexioStatus = FLEXIO_UART_IP_STATUS_ERROR;
    uint32 remainingBytes;
    uint32 T_timeout = 0xFFFFFF;
    uint8 Rx_Buffer[MSG_LEN];

    memset(Rx_Buffer, 0 , MSG_LEN);

    if (receiver == FLEXIO_RECEIVER)
    {
        /* Uart_AsyncReceive transmit data */
      //  flexioStatus = Flexio_Uart_Ip_AsyncReceive(UART_FLEXIO_RX_CHANNEL, Rx_Buffer, length);
     //   if (FLEXIO_UART_IP_STATUS_SUCCESS != flexioStatus)
      //  {
      //      return FALSE;
      //  }
        /* Uart_AsyncSend transmit data */
        lpuartStatus = Lpuart_Uart_Ip_AsyncSend(UART_LPUART_INTERNAL_CHANNEL, pBuffer, length);
        if (LPUART_UART_IP_STATUS_SUCCESS != lpuartStatus)
        {
            return FALSE;
        }

        /* Check for no on-going transmission */
        do
        {
            lpuartStatus = Lpuart_Uart_Ip_GetTransmitStatus(UART_LPUART_INTERNAL_CHANNEL, &remainingBytes);
        } while (LPUART_UART_IP_STATUS_BUSY == lpuartStatus && 0 < T_timeout--);

        T_timeout = 0xFFFFFF;

     //   do
     //   {
      //      flexioStatus = Flexio_Uart_Ip_GetStatus(UART_FLEXIO_RX_CHANNEL, &remainingBytes);
     //   } while (FLEXIO_UART_IP_STATUS_BUSY == flexioStatus && 0 < T_timeout--);

     //   if ((FLEXIO_UART_IP_STATUS_SUCCESS != flexioStatus) || (LPUART_UART_IP_STATUS_SUCCESS != lpuartStatus))
      //  {
      //      return FALSE;
      //  }
    }
    else
    {
        /* Uart_AsyncReceive transmit data */
        lpuartStatus = Lpuart_Uart_Ip_AsyncReceive(UART_LPUART_INTERNAL_CHANNEL, Rx_Buffer, length);
        if (LPUART_UART_IP_STATUS_SUCCESS != lpuartStatus)
        {
            return FALSE;
        }

        do
        {
            lpuartStatus = Lpuart_Uart_Ip_GetReceiveStatus(UART_LPUART_INTERNAL_CHANNEL, &remainingBytes);
        } while (LPUART_UART_IP_STATUS_BUSY == lpuartStatus && 0 < T_timeout--);


    }

    if(!User_Str_Cmp(pBuffer, (const uint8 *)Rx_Buffer, length))
    {
        return FALSE;
    }

    return TRUE;
}



/*!
  \brief The main function for the project.
  \details The startup initialization sequence is the following:
 * - startup asm routine
 * - main()
*/

#define LED_PORT	IP_PTD
#define LED_PIN		0U


void delay(volatile int cycles)
{
	while(cycles--) ;
}
int main(void)
{
    /* Write your code here */
	volatile boolean isSendMsg1Success = FALSE;
	volatile boolean isSendMsg2Success = FALSE;




	    Clock_Ip_Init(&Clock_Ip_aClockConfig[0]);

#if defined (FEATURE_CLOCK_IP_HAS_SPLL_CLK)
    while ( CLOCK_IP_PLL_LOCKED != Clock_Ip_GetPllStatus() )
    {
        /* Busy wait until the System PLL is locked */
    }

    Clock_Ip_DistributePll();
#endif
    /* Initialize all pins */
    Port_Ci_Port_Ip_Init(NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals, g_pin_mux_InitConfigArr_PortContainer_0_BOARD_InitPeripherals);

    /* Init Flexio common Mcl  */
    //Flexio_Mcl_Ip_InitDevice(&Flexio_Ip_xFlexioInit);

    /* Initialize IRQs */
    IntCtrl_Ip_Init(&IntCtrlConfig_0);

    /* Initializes an UART driver*/
    Lpuart_Uart_Ip_Init(UART_LPUART_INTERNAL_CHANNEL, &Lpuart_Uart_Ip_xHwConfigPB_0);
   // Flexio_Uart_Ip_Init(UART_FLEXIO_RX_CHANNEL, &Flexio_Uart_Ip_xHwConfigPB_0);
   // Flexio_Uart_Ip_Init(UART_FLEXIO_TX_CHANNEL, &Flexio_Uart_Ip_xHwConfigPB_1);


 //   isSendMsg1Success = Send_Data(FLEXIO_RECEIVER, (const uint8 *)WELCOME_MSG_1, strlen(WELCOME_MSG_1));

//    isSendMsg2Success = Send_Data(LPUART_RECEIVER, (const uint8 *)WELCOME_MSG_2, strlen(WELCOME_MSG_2));


    while(1){
    	Lpuart_Uart_Ip_SyncSend(
    	        UART_LPUART_INTERNAL_CHANNEL,
    	        (uint8*)WELCOME_MSG_1,
    	        strlen(WELCOME_MSG_1),
    	        10000);   // timeout us


    	Gpio_Dio_Ip_WritePin(LED_PORT, LED_PIN, 1U);
    	delay(720000);
    	Gpio_Dio_Ip_WritePin(LED_PORT, LED_PIN, 0U);
    	delay(720000);





    	 for(volatile uint32 i = 0; i < 8000000; i++); // delay



    }




    for(;;)
    {
        if(exit_code != 0)
        {
            break;
        }
    }
    return exit_code;
}

/** @} */

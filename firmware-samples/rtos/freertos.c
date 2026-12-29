/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                             www.st.com/SLA0044
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */     

#include "refer.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
osThreadId SaveIOEventTaskHandle;
osThreadId ScanGsmTaskHandle;
osThreadId SaveSysEventTasHandle;
osThreadId SendSmsTaskHandle;
uint32_t SendSmsTaskBuffer[ 2048 ];
osStaticThreadDef_t SendSmsTaskControlBlock;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
   
/* USER CODE END FunctionPrototypes */

void TH_SAVE_IO_EVENT(void const * argument);
void TH_SCAN_GSM(void const * argument);
void TH_SAVE_SYS_EVENT(void const * argument);
void TH_SEND_SMS(void const * argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];
  
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
  *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
  *ppxIdleTaskStackBuffer = &xIdleStack[0];
  *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
  /* place for user code */
}                   
/* USER CODE END GET_IDLE_TASK_MEMORY */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
       
  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of SaveIOEventTask */
  osThreadDef(SaveIOEventTask, TH_SAVE_IO_EVENT, osPriorityHigh, 0, 1024);
  SaveIOEventTaskHandle = osThreadCreate(osThread(SaveIOEventTask), NULL);

  /* definition and creation of ScanGsmTask */
  osThreadDef(ScanGsmTask, TH_SCAN_GSM, osPriorityAboveNormal, 0, 2048);
  ScanGsmTaskHandle = osThreadCreate(osThread(ScanGsmTask), NULL);

  /* definition and creation of SaveSysEventTas */
 // osThreadDef(SaveSysEventTas, TH_SAVE_SYS_EVENT, osPriorityHigh, 0, 512);
 // SaveSysEventTasHandle = osThreadCreate(osThread(SaveSysEventTas), NULL);

  /* definition and creation of SendSmsTask */
  osThreadStaticDef(SendSmsTask, TH_SEND_SMS, osPriorityAboveNormal, 0, 10240, SendSmsTaskBuffer, &SendSmsTaskControlBlock);
  SendSmsTaskHandle = osThreadCreate(osThread(SendSmsTask), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_TH_SAVE_IO_EVENT */
/**
* @brief Function implementing the SaveIOEventTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_TH_SAVE_IO_EVENT */
void TH_SAVE_IO_EVENT(void const * argument)
{
  /* USER CODE BEGIN TH_SAVE_IO_EVENT */
	{	osDelay(20);	}	
	Monitor_ShowNewline();
	Monitor_ShowDateTime();
	Monitor_ShowString((uint8_t*)"\tTH_SAVE_IO_EVENT\n");
	
	static uint32_t tmrChkProg			 			= 2000;
	static uint32_t tmrChkClock 					= 1000;
	static uint8_t 	lastDay 							= 0;
	static uint8_t 	lastYear							= 0;
	static uint8_t 	lastMonth							= 0;
	
	static uint8_t 	currDay								= 0;
	static uint8_t 	currYear							= 0;
	static uint8_t 	currMonth							= 0;
	
	static RTC_TimeTypeDef stime;
	static RTC_DateTypeDef sdate;
	
	{	osDelay(1000);	}	
  /* Infinite loop */
  for(;;)
  {
		//MX_IWDG_Refresh();
		
    osDelay(100);
		//GPIO_CONTROL_TurnOn();
		//continue;
		//if(!HooshYar_Setting.MEM1_DETECTED) 		{		continue;		}
		if(!MEM1_IsDeviceEnabled())							{		continue;		}
		
		if((HAL_GetTick() - tmrChkClock > 200))
		{
			if(HAL_RTC_GetTime(&hrtc,&stime,RTC_FORMAT_BIN) == HAL_OK)
			{
				if(HAL_RTC_GetDate(&hrtc,&sdate,RTC_FORMAT_BIN) == HAL_OK)
				{
					currYear	=	sdate.Year;
					currMonth	=	sdate.Month;
					currDay 	= sdate.Date;
					//uint16_t ms = ((hrtc.Init.SynchPrediv - stime.SubSeconds) * 1000) / (hrtc.Init.SynchPrediv+1);
				}
			}
			tmrChkClock = HAL_GetTick();
			osDelay(1);
		}
		if(HooshYar_Setting.UP_DATE_TIME_NU && (lastYear != currYear || lastMonth != currMonth || lastDay != currDay))
		{
			GPIO_CONTROL();
			tmrChkProg						= HAL_GetTick();
			lastDay = sdate.Date;	
			lastYear	=	sdate.Year;
			lastMonth	=	sdate.Month;
			osDelay(1);
		}
		
		if((HAL_GetTick() - tmrChkProg > 333))
		{
			GPIO_CONTROL();
			tmrChkProg						= HAL_GetTick();
			osDelay(1);
		}
		
  }
  /* USER CODE END TH_SAVE_IO_EVENT */
}

/* USER CODE BEGIN Header_TH_SCAN_GSM */
/**
* @brief Function implementing the ScanGsmTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_TH_SCAN_GSM */
void TH_SCAN_GSM(void const * argument)
{
  /* USER CODE BEGIN TH_SCAN_GSM */
	osDelay(100);
	Monitor_ShowNewline();
	Monitor_ShowDateTime();
	Monitor_ShowString((uint8_t*)"\tTH_SCAN_GSM\tRUNNING...\r\n");
	
  /* Infinite loop */
	static uint32_t tmrScanPort = 0;
	static uint32_t tmrCheckRI  = 0;
	static bool isShown						= false;
  for(;;)
  {
		if((HAL_GetTick() - tmrScanPort >= 6) && HooshYar_Setting.EQUEP_GSM_ENABLE)
		{
			GPIO_PinState  state = HAL_GPIO_ReadPin(GSM_RI_GPIO_Port,GSM_RI_Pin);
			
			if(state == GPIO_PIN_SET && !SIM808_CONFIG.IS_RI_SIGNAL && !isShown)
			{
				isShown = true;
			}
			else if( state == GPIO_PIN_RESET && SIM808_CONFIG.IS_RI_SIGNAL && isShown)
			{
				isShown = false;
			}
			
			if(state == GPIO_PIN_SET)
			{ 
				SIM808_CONFIG.IS_RI_SIGNAL = true;
				
				tmrCheckRI 										= HAL_GetTick();
			}
			else if(state == GPIO_PIN_RESET && (HAL_GetTick() - tmrCheckRI >= 60 * 1000))
			{ 
//				SIM808_CONFIG.IS_RI_SIGNAL 		= false;
//				idxWriteScanRxGsm 						= idxReadScanRxGsm = SCAN_RX_GSM_START;
//				GSM_ParamReset();
				
				tmrCheckRI 										= HAL_GetTick();
			}
			

			//if(SIM808_CONFIG.IS_RI_SIGNAL)
			{
				SIMCOM_SIM808_ScanPort();
				MX_IWDG_Refresh();
			}
			tmrScanPort = HAL_GetTick();
		}		
		osDelay(3);
		
  }
  /* USER CODE END TH_SCAN_GSM */
}

/* USER CODE BEGIN Header_TH_SAVE_SYS_EVENT */
/**
* @brief Function implementing the SaveSysEventTas thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_TH_SAVE_SYS_EVENT */
void TH_SAVE_SYS_EVENT(void const * argument)
{
  /* USER CODE BEGIN TH_SAVE_SYS_EVENT */
	osDelay(10);	
	//osDelay(10000);
  /* Infinite loop */
  for(;;)
  {
		
    osDelay(1000);
		//MX_IWDG_Refresh();
		
		
  }
  /* USER CODE END TH_SAVE_SYS_EVENT */
}

/* USER CODE BEGIN Header_TH_SEND_SMS */
/**
* @brief Function implementing the SendSmsTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_TH_SEND_SMS */
void TH_SEND_SMS(void const * argument)
{
  /* USER CODE BEGIN TH_SEND_SMS */
	osDelay(10);
	Monitor_ShowString((uint8_t*)"\n**************************************************************");
	Monitor_ShowString((uint8_t*)"\n**************************************************************");
	Monitor_ShowString((uint8_t*)"\n\t\tWelcome To HooshYar Controller");
	Monitor_ShowString((uint8_t*)"\n**************************************************************");
	Monitor_ShowString((uint8_t*)"\n\t\tHardware Electronic Designed");
	Monitor_ShowString((uint8_t*)"\n\t\tHardware Firmware Designed");
	Monitor_ShowString((uint8_t*)"\n\t\tAndroid software Designed");
	Monitor_ShowString((uint8_t*)"\n\t\tContact : +98 xxx xxx xxxx");
	Monitor_ShowString((uint8_t*)"\n\t\tAll Right Resereved by");
	Monitor_ShowString((uint8_t*)"\n\t\tBEHZAD ASADI ISFAHANI");
	Monitor_ShowString((uint8_t*)"\n**************************************************************");
	osDelay(10);
	if(1)
	{		
		Monitor_ShowNewline();
		Monitor_ShowDateTime();
		Monitor_ShowString((uint8_t*)"\tTH_SEND_SMS\tRUNNING...\r\n");
	}
	
	HOOSHYAR_Init();
	
	static uint32_t tmrReadStatus								= 0;
	static uint32_t tmrReadStatusDelay					= 10 * 1000;

	
	static uint32_t tmrTimeUpdateTimeout				= 0;
	static uint32_t tmrTimeUpdate								= 0;
	static uint32_t tmrTimeUpdateDelay					=	10 * 1000;
	
	static uint32_t tmrHttpTxDataTimeout				= 0;
	static uint32_t tmrHttpTxData								=	0;
	static uint32_t tmrHttpTxDataDelay					=	20 * 1000;
	
	static uint32_t tmrHttpTxLiveTimeout				= 0;
	static uint32_t tmrHttpTxLive								= 0;
	static uint32_t tmrHttpTxLiveDelay					=	20 * 1000;
	
	
	static uint32_t tmrBtTxDataTimeout					= 0;
	static uint32_t tmrBtTxData									=	0;
	static uint32_t tmrBtTxDataDelay						=	3.5 * 1000;
	
	static uint32_t tmrLoadSetting							=	0;
	
	static uint32_t tmrRISignalLost							= 0;
	bool isConnected = false;
	bool isDisconnected = false;
	//////////////////////////////////////////////
	uint32_t				ntpInterDate 					= 0;
	uint32_t				httpInterDate 				= 0;
	
	uint8_t					ntpUrl[BUF_SIZE_URL] 	= {0};
	uint8_t					httpUrl[BUF_SIZE_URL] = {0};
	
	float 															zone ;
	DEVICE_SERVER_SETTING 							ntpServer;
	ntpServer.URL 								= 		ntpUrl;
	
	DEVICE_SERVER_SETTING 							httpServer;
	httpServer.URL 								= 		httpUrl;
	//////////////////////////////////////////////
  /* Infinite loop */
	
  for(;;)
	{
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
		if(HAL_GetTick() - tmrLoadSetting > 60 * 1000)
		{
			memset(ntpUrl, 0, BUF_SIZE_URL);
			if(!MEM1_LoadSettingNtpServer(&ntpServer,&zone))		{Monitor_ShowString((uint8_t*)"\n\n!!!!WARNING!!!! NTP SERVER SETTING NOT LOADED!!!!\n\n");}
			if(ntpInterDate != ntpServer.INTERVAL_SEND_DATA)		{ntpInterDate = ntpServer.INTERVAL_SEND_DATA;		tmrTimeUpdateDelay = 2 * 1000;}
			//HooshYar_Setting.NTP_SETVER_DAYLIGHT_SAVING = false;
			
			memset(httpUrl, 0, BUF_SIZE_URL);
			if(!MEM1_LoadSettingHwServer(&httpServer))					{Monitor_ShowString((uint8_t*)"\n\n!!!!WARNING!!!! HTTP SERVER SETTING NOT LOADED!!!!\n\n");}
			if(httpInterDate != httpServer.INTERVAL_SEND_DATA)	{httpInterDate = httpServer.INTERVAL_SEND_DATA;		tmrHttpTxDataDelay = 2 * 1000;}
			
			tmrLoadSetting = HAL_GetTick();
		}
    osDelay(100);
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^

		/*		
		if(SIM808_CONFIG.IS_RI_SIGNAL){tmrRISignalLost = HAL_GetTick();}
		
		if(HooshYar_Setting.EQUEP_GSM_ENABLE && !SIM808_CONFIG.IS_RI_SIGNAL && (HAL_GetTick() - tmrRISignalLost >= 5 * 60 * 1000))
		{
			GSM_HardwareWakeup();
			isConnected 											= false;				
			#ifdef DRIVER_SHOW_MESSAGE
			Monitor_ShowNewline();
			Monitor_ShowDateTime();
			Monitor_ShowChar('\t');
			Monitor_ShowString((uint8_t*)"RI Signal Problem, GSM will reset to fix");
			#endif
			
			tmrRISignalLost 									= HAL_GetTick();
			
			GSM_HardwareReset();
			osDelay(5000);
			BluetootCheckStep = 0;
			tmrReadStatus 										= HAL_GetTick();
			tmrTimeUpdate 										= HAL_GetTick()	+	5000;
			tmrHttpTxData											= HAL_GetTick()	+	5000;
			tmrHttpTxLive											= HAL_GetTick()	+	5000;
			
		}
		*/
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
		if(HooshYar_Setting.EQUEP_GSM_ENABLE && !HooshYar_Setting.NTP_UPDATE_WORKING && !HooshYar_Setting.IS_DEVICE_TRANSMITING &&
			!HooshYar_Setting.Device_Bluetooth.RECEIVING_NU)	//TODO: READ STATUS
		{
			if(HAL_GetTick() - tmrReadStatus >= tmrReadStatusDelay)
			{
				GSM_HardwareWakeup();
				GSM_ReadStatus();
				if(SIM808_Init_Step  == GSM_INIT_FINISHED)
				{
					HooshYar_Setting.WAS_DEVICE_INITED = true;
					//while(1) {
						
						
						//char * text="This is a Test\n";
						//SIMCOM_SIM808_WriteSms((uint8_t*)"+989356444348",(uint8_t*)text);
						//osDelay(5000);
						
						
						//SIMCOM_SIM808_ReadSendSms();
						
						//osDelay(10000);
					//}
					//while(1)
					//{
						//SIMCOM_SIM808_WritePhoneNumber((uint8_t*)"+989356444348",(uint8_t*)"DESIGNER",1);
						//SIMCOM_SIM808_WritePhoneNumber((uint8_t*)"+989227358385",(uint8_t*)"MANAGER",2);
						//osDelay(10000);
					//}	
					GSM_HardwareSleep();
					SIM808_Init_Step 								= GSM_INIT_AT;
					tmrReadStatusDelay 							= 4* 30*1000;
					tmrReadStatus 									= HAL_GetTick();
					
					HOOSHYAR_ShowParams();
				}
				tmrRISignalLost 									= HAL_GetTick();
			}
			osDelay(1);
		}
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
		if((ntpServer.ENABLE & 0x80) == 0x80  &&  !HooshYar_Setting.IS_DEVICE_TRANSMITING && 
			/*(HooshYar_Setting.Device_Bluetooth.DEVTYPE_NU && !HooshYar_Setting.Device_Bluetooth.RECEIVING_NU) && */
			/*HooshYar_Setting.WAS_DEVICE_INITED && */
			(HAL_GetTick() - tmrTimeUpdate >= tmrTimeUpdateDelay))
		{
			GSM_HardwareWakeup();
			if(!isConnected && GSM_ConnectToInternet())
			{
				isConnected 																			= true;
				tmrTimeUpdateTimeout 															= HAL_GetTick();
				Monitor_ShowNewline();
				Monitor_ShowDateTime();
				Monitor_ShowString((uint8_t*)"\tConnected\n");
			}
			if(HooshYar_Setting.EQUEP_GSM_ENABLE && isConnected)// && !HooshYar_Setting.EQUEP_GSM_INTERNET_CON_BUSY)
			{
				HooshYar_Setting.NTP_UPDATE_WORKING 					= true;
				if(GSM_UpdateTime())
				{
					isDisconnected 															= false;
					HooshYar_Setting.NTP_UPDATE_WORKING 				= false;
					tmrTimeUpdateDelay 													= ntpServer.INTERVAL_SEND_DATA;
					tmrTimeUpdate 															= HAL_GetTick();
				}
			}
			osDelay(1);
		}
		if(HooshYar_Setting.NTP_UPDATE_WORKING)
		{
			if((HAL_GetTick() - tmrTimeUpdateTimeout >= 1 * 30 * 1000))//TODO: Updating Lock Avoid
			{
				Monitor_ShowString((uint8_t*)"\n\tNTP Timeout\n");
				HooshYar_Setting.NTP_UPDATE_WORKING 					= false;
				isDisconnected 																= false;
				GSM_UpdateTimeReset();
				tmrTimeUpdateDelay 													= 1* 60 * 1000;
				tmrTimeUpdate 															= HAL_GetTick();
			}
		}
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
	  /*
		if(0 && MEM1_IsBtEnabled())
		{
			if((HAL_GetTick() - tmrBtTxData >= tmrBtTxDataDelay))
			{
				BT_Check();
				tmrBtTxData = HAL_GetTick();
				osDelay(1);
			}
		}
		*/
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
		if(HooshYar_Setting.Device_Bluetooth.DEVTYPE_NU)
		{
			//DO nothing
		}
		else if(httpServer.ENABLE)
		{
			if(HooshYar_Setting.WAS_DEVICE_INITED && (HAL_GetTick() - tmrHttpTxData >= tmrHttpTxDataDelay))
			{
				GSM_HardwareWakeup();
				if(!isConnected && GSM_ConnectToInternet())
				{
					isConnected 																			= true;
					tmrHttpTxDataTimeout 															= HAL_GetTick();
					Monitor_ShowNewline();
					Monitor_ShowDateTime();
					Monitor_ShowString((uint8_t*)"\tConnected\n");
				}
				if(HooshYar_Setting.EQUEP_GSM_ENABLE && isConnected)
				{
					HooshYar_Setting.HTTP_SERVER_DATA_WORKING					= true;
					if(GSM_HttpTransmitReceive())
					{
						isDisconnected 																	= false;
						HooshYar_Setting.HTTP_SERVER_DATA_WORKING				= false;
						tmrHttpTxDataDelay 															= httpServer.INTERVAL_SEND_DATA;
						tmrHttpTxData 																	= HAL_GetTick();
					}
				}
			}
			//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
			//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
			else if(HooshYar_Setting.WAS_DEVICE_INITED && (HAL_GetTick() - tmrHttpTxLive >= tmrHttpTxLiveDelay))
			{
				GSM_HardwareWakeup();
				if(!isConnected && GSM_ConnectToInternet())
				{
					isConnected 																			= true;
					tmrHttpTxLiveTimeout 															= HAL_GetTick();
					Monitor_ShowNewline();
					Monitor_ShowDateTime();
					Monitor_ShowString((uint8_t*)"\tConnected\n");
				}
				if(HooshYar_Setting.EQUEP_GSM_ENABLE && isConnected)
				{
					HooshYar_Setting.HTTP_SERVER_LIVE_WORKING				= true;
					
					if(GSM_HttpTransmitReceive())
					{
						isDisconnected 																= false;
						HooshYar_Setting.HTTP_SERVER_LIVE_WORKING			= false;
						tmrHttpTxLiveDelay 														= httpServer.INTERVAL_SEND_LIVE;
						tmrHttpTxLive 																= HAL_GetTick();
					}
				}
			}
		}
		if(HooshYar_Setting.HTTP_SERVER_DATA_WORKING)
		{
			if((HAL_GetTick() - tmrHttpTxDataTimeout >=  3 * 60 * 1000))//TODO: Updating Lock Avoid
			{
				Monitor_ShowString((uint8_t*)"\n\tHTTP DATA Timeout\n");
				HooshYar_Setting.HTTP_SERVER_DATA_WORKING				= false;
				isDisconnected 																	= false;
				GSM_HttpReceiveReset();
				tmrHttpTxDataDelay  														= 1 * 5 * 1000;
				tmrHttpTxData 																	= HAL_GetTick();
			}
		}
		if(HooshYar_Setting.HTTP_SERVER_LIVE_WORKING)
		{
			if((HAL_GetTick() - tmrHttpTxLiveTimeout >=  1 * 30 * 1000))//TODO: Updating Lock Avoid
			{
				Monitor_ShowString((uint8_t*)"\n\tHTTP LIVE Timeout\n");
				HooshYar_Setting.HTTP_SERVER_LIVE_WORKING				= false;
				isDisconnected 																  = false;
				GSM_HttpReceiveReset();
				tmrHttpTxLiveDelay  														= 1 * 5 * 1000;
				tmrHttpTxLive 																	= HAL_GetTick();
			}
		}
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
		
		if(HooshYar_Setting.EQUEP_GSM_ENABLE &&
			 (!((ntpServer.ENABLE & 0x80) == 0x80 ) ||  !HooshYar_Setting.NTP_UPDATE_WORKING) &&
		
			 (!httpServer.ENABLE || !HooshYar_Setting.HTTP_SERVER_DATA_WORKING) &&
		
			 (!httpServer.ENABLE || !HooshYar_Setting.HTTP_SERVER_LIVE_WORKING) &&

				/*		//Use Tcp Instead of HTTP
			 (!HooshYar_Setting.TCP_SERVER_ENABLE	|| 
								(HooshYar_Setting.TCP_SERVER_ENABLE	&& !HooshYar_Setting.TCP_SERVER_DATA_WORKING)) &&

			 (!HooshYar_Setting.TCP_SERVER_ENABLE	|| 
								(HooshYar_Setting.TCP_SERVER_ENABLE	&& !HooshYar_Setting.TCP_SERVER_LIVE_WORKING)) &&
				*/
				(!isDisconnected))//&& isConnected
		{
			isConnected 																			= 				false;
			//Monitor_ShowString((uint8_t*)"\n\t\t\tDisconnecting\n");
			if(GSM_DisconnectFromInternet()){
				isDisconnected  																= 				true;
				Monitor_ShowNewline();
				Monitor_ShowDateTime();
				Monitor_ShowString((uint8_t*)"\tDisconnected\n");
				//TODO: GSM_SLEEP();
				GSM_HardwareSleep();
			}
		}
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
		//!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^!-*^
  }
  /* USER CODE END TH_SEND_SMS */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
     
/* USER CODE END Application */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

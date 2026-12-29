#include "gpio_control.h"


//1399-08-10 Behzad Asadi Isfahani as BAI
GPIO_PinState GPIO_CONTROL_GetInput(uint8_t in)
{
	//case 0:	{		return HAL_GPIO_ReadPin(MCU_Input1_GPIO_Port,		MCU_Input1_Pin		);	}
	switch(in)
	{
		case 0:	{		return HAL_GPIO_ReadPin(MCU_Input5_GPIO_Port,		MCU_Input5_Pin		);	}
		case 1:	{		return HAL_GPIO_ReadPin(MCU_Input3_GPIO_Port,		MCU_Input3_Pin		);	}
		case 2:	{		return HAL_GPIO_ReadPin(MCU_Input1_GPIO_Port,		MCU_Input1_Pin		);	}
		case 3:	{		return HAL_GPIO_ReadPin(MCU_Input7_GPIO_Port,		MCU_Input7_Pin		);	}		
		case 4:	{		return HAL_GPIO_ReadPin(MCU_Input2_GPIO_Port,		MCU_Input2_Pin		);	}
		case 5:	{		return HAL_GPIO_ReadPin(MCU_Input4_GPIO_Port,		MCU_Input4_Pin		);	}
		case 6:	{		return HAL_GPIO_ReadPin(MCU_Input6_GPIO_Port,		MCU_Input6_Pin		);	}
		case 7:	{		return HAL_GPIO_ReadPin(MCU_Input10_GPIO_Port,	MCU_Input10_Pin		);	}
		case 8:	{		return HAL_GPIO_ReadPin(MCU_Input9_GPIO_Port,		MCU_Input9_Pin		);	}
		case 9:	{		return HAL_GPIO_ReadPin(MCU_Input8_GPIO_Port,		MCU_Input8_Pin		);	}
		default:{		break;/*not supportted*/	}
	}
	return GPIO_PIN_RESET;
}
//1399-08-10 Behzad Asadi Isfahani as BAI
void GPIO_CONTROL_SetInput(uint8_t in)
{
	//switch(in)
	//{
	//	case 0:	{		HAL_GPIO_WritePin(MCU_Input1_GPIO_Port,		MCU_Input1_Pin,		GPIO_PIN_SET); 	break;	}
	//	case 1:	{		HAL_GPIO_WritePin(MCU_Input2_GPIO_Port,		MCU_Input2_Pin,		GPIO_PIN_SET); 	break;	}
	//	case 2:	{		HAL_GPIO_WritePin(MCU_Input3_GPIO_Port,		MCU_Input3_Pin,		GPIO_PIN_SET); 	break;	}
	//	case 3:	{		HAL_GPIO_WritePin(MCU_Input4_GPIO_Port,		MCU_Input4_Pin,		GPIO_PIN_SET); 	break;	}
	//	case 4:	{		HAL_GPIO_WritePin(MCU_Input5_GPIO_Port,		MCU_Input5_Pin,		GPIO_PIN_SET); 	break;	}
	//	case 5:	{		HAL_GPIO_WritePin(MCU_Input6_GPIO_Port,		MCU_Input6_Pin,		GPIO_PIN_SET); 	break;	}
	//	case 6:	{		HAL_GPIO_WritePin(MCU_Input7_GPIO_Port,		MCU_Input7_Pin,		GPIO_PIN_SET); 	break;	}
	//	case 7:	{		HAL_GPIO_WritePin(MCU_Input8_GPIO_Port,		MCU_Input8_Pin,		GPIO_PIN_SET); 	break;	}
	//	case 8:	{		HAL_GPIO_WritePin(MCU_Input9_GPIO_Port,		MCU_Input9_Pin,		GPIO_PIN_SET); 	break;	}
	//	case 9:	{		HAL_GPIO_WritePin(MCU_Input10_GPIO_Port,	MCU_Input10_Pin,	GPIO_PIN_SET); 	break;	}
	//	default:{		break;/*not supportted*/	}
	//}
	//if(HooshYar_Setting.SHOW.SHOW_GPIO_MESSAGE)
	//{
	//	Monitor_ShowNewline();
	//	Monitor_ShowDateTime();
	//	Monitor_ShowString((uint8_t*)"\t Turning on INPUT #");
	//	Monitor_ShowDecimal(in);
	//	Monitor_ShowNewline();
	//}
	return;
}
//1399-08-10 Behzad Asadi Isfahani as BAI
void GPIO_CONTROL_ResetInput(uint8_t in)
{
	//switch(in)
	//{
	//	case 0:	{		HAL_GPIO_WritePin(MCU_Input1_GPIO_Port,		MCU_Input1_Pin,		GPIO_PIN_RESET); 	break;	}
	//	case 1:	{		HAL_GPIO_WritePin(MCU_Input2_GPIO_Port,		MCU_Input2_Pin,		GPIO_PIN_RESET); 	break;	}
	//	case 2:	{		HAL_GPIO_WritePin(MCU_Input3_GPIO_Port,		MCU_Input3_Pin,		GPIO_PIN_RESET); 	break;	}
	//	case 3:	{		HAL_GPIO_WritePin(MCU_Input4_GPIO_Port,		MCU_Input4_Pin,		GPIO_PIN_RESET); 	break;	}
	//	case 4:	{		HAL_GPIO_WritePin(MCU_Input5_GPIO_Port,		MCU_Input5_Pin,		GPIO_PIN_RESET); 	break;	}
	//	case 5:	{		HAL_GPIO_WritePin(MCU_Input6_GPIO_Port,		MCU_Input6_Pin,		GPIO_PIN_RESET); 	break;	}
	//	case 6:	{		HAL_GPIO_WritePin(MCU_Input7_GPIO_Port,		MCU_Input7_Pin,		GPIO_PIN_RESET); 	break;	}
	//	case 7:	{		HAL_GPIO_WritePin(MCU_Input8_GPIO_Port,		MCU_Input8_Pin,		GPIO_PIN_RESET); 	break;	}
	//	case 8:	{		HAL_GPIO_WritePin(MCU_Input9_GPIO_Port,		MCU_Input9_Pin,		GPIO_PIN_RESET); 	break;	}
	//	case 9:	{		HAL_GPIO_WritePin(MCU_Input10_GPIO_Port,	MCU_Input10_Pin,	GPIO_PIN_RESET); 	break;	}
	//	default:{		break;/*not supportted*/	}
	//}
	//if(HooshYar_Setting.SHOW.SHOW_GPIO_MESSAGE)
	//{
	//	Monitor_ShowNewline();
	//	Monitor_ShowDateTime();
	//	Monitor_ShowString((uint8_t*)"\t Turning on INPUT #");
	//	Monitor_ShowDecimal(in);
	//	Monitor_ShowNewline();
	//}
	return;
}
//1399-08-10 Behzad Asadi Isfahani as BAI
GPIO_PinState GPIO_CONTROL_GetOutput(uint8_t out)
{
	switch(out)
	{
		case 0:	{		return HAL_GPIO_ReadPin(DO6_GPIO_Port,	DO6_Pin );	}
		case 1:	{		return HAL_GPIO_ReadPin(DO7_GPIO_Port,	DO7_Pin	);	}
		case 2:	{		return HAL_GPIO_ReadPin(DO16_GPIO_Port,	DO16_Pin);	}
		case 3:	{		return HAL_GPIO_ReadPin(DO17_GPIO_Port,	DO17_Pin);	}
		case 4:	{		return HAL_GPIO_ReadPin(DO1B_GPIO_Port,	DO1B_Pin);	}
		case 5:	{		return HAL_GPIO_ReadPin(DO1C_GPIO_Port,	DO1C_Pin);	}
		case 6:	{		return HAL_GPIO_ReadPin(DO1D_GPIO_Port,	DO1D_Pin);	}
		case 7:	{		return HAL_GPIO_ReadPin(DO1A_GPIO_Port,	DO1A_Pin);	}
		case 8:	{		return HAL_GPIO_ReadPin(DO19_GPIO_Port,	DO19_Pin);	}
		case 9:	{		return HAL_GPIO_ReadPin(DO18_GPIO_Port,	DO18_Pin);	}
		default:{		break;/*not supportted*/	}
	}
	return GPIO_PIN_RESET;
}
//1399-08-10 Behzad Asadi Isfahani as BAI
void GPIO_CONTROL_SetOutput(uint8_t out)
{
	switch(out)
	{
		case 0:	{		HAL_GPIO_WritePin(DO6_GPIO_Port,	DO6_Pin,	GPIO_PIN_SET); 	break;	}
		case 1:	{		HAL_GPIO_WritePin(DO7_GPIO_Port,	DO7_Pin,	GPIO_PIN_SET); 	break;	}
		case 2:	{		HAL_GPIO_WritePin(DO16_GPIO_Port,	DO16_Pin,	GPIO_PIN_SET); 	break;	}
		case 3:	{		HAL_GPIO_WritePin(DO17_GPIO_Port,	DO17_Pin,	GPIO_PIN_SET); 	break;	}
		case 4:	{		HAL_GPIO_WritePin(DO1B_GPIO_Port,	DO1B_Pin,	GPIO_PIN_SET); 	break;	}
		case 5:	{		HAL_GPIO_WritePin(DO1C_GPIO_Port,	DO1C_Pin,	GPIO_PIN_SET); 	break;	}
		case 6:	{		HAL_GPIO_WritePin(DO1D_GPIO_Port,	DO1D_Pin,	GPIO_PIN_SET); 	break;	}
		case 7:	{		HAL_GPIO_WritePin(DO1A_GPIO_Port,	DO1A_Pin,	GPIO_PIN_SET); 	break;	}
		case 8:	{		HAL_GPIO_WritePin(DO19_GPIO_Port,	DO19_Pin,	GPIO_PIN_SET); 	break;	}
		case 9:	{		HAL_GPIO_WritePin(DO18_GPIO_Port,	DO18_Pin,	GPIO_PIN_SET); 	break;	}
		default:{		break;/*not supportted*/	}
	}
	if(HooshYar_Setting.SHOW.SHOW_GPIO_MESSAGE)
	{
		Monitor_ShowNewline();
		Monitor_ShowDateTime();
		Monitor_ShowString((uint8_t*)"\t Turning on OUTPUT #");
		Monitor_ShowDecimal(out);
		Monitor_ShowNewline();
	}
	return;
}
//1399-08-10 Behzad Asadi Isfahani as BAI
void GPIO_CONTROL_ResetOutput(uint8_t out)
{
	switch(out)
	{
		case 0:	{		HAL_GPIO_WritePin(DO6_GPIO_Port,	DO6_Pin,	GPIO_PIN_RESET); 	break;	}
		case 1:	{		HAL_GPIO_WritePin(DO7_GPIO_Port,	DO7_Pin,	GPIO_PIN_RESET); 	break;	}
		case 2:	{		HAL_GPIO_WritePin(DO16_GPIO_Port,	DO16_Pin,	GPIO_PIN_RESET); 	break;	}
		case 3:	{		HAL_GPIO_WritePin(DO17_GPIO_Port,	DO17_Pin,	GPIO_PIN_RESET); 	break;	}
		case 4:	{		HAL_GPIO_WritePin(DO1B_GPIO_Port,	DO1B_Pin,	GPIO_PIN_RESET); 	break;	}
		case 5:	{		HAL_GPIO_WritePin(DO1C_GPIO_Port,	DO1C_Pin,	GPIO_PIN_RESET); 	break;	}
		case 6:	{		HAL_GPIO_WritePin(DO1D_GPIO_Port,	DO1D_Pin,	GPIO_PIN_RESET); 	break;	}
		case 7:	{		HAL_GPIO_WritePin(DO1A_GPIO_Port,	DO1A_Pin,	GPIO_PIN_RESET); 	break;	}
		case 8:	{		HAL_GPIO_WritePin(DO19_GPIO_Port,	DO19_Pin,	GPIO_PIN_RESET); 	break;	}
		case 9:	{		HAL_GPIO_WritePin(DO18_GPIO_Port,	DO18_Pin,	GPIO_PIN_RESET); 	break;	}
		default:{		break;/*not supportted*/	}
	}
	if(HooshYar_Setting.SHOW.SHOW_GPIO_MESSAGE)
	{
		Monitor_ShowNewline();
		Monitor_ShowDateTime();
		Monitor_ShowString((uint8_t*)"\t Turning off OUTPUT #");
		Monitor_ShowDecimal(out);
		Monitor_ShowNewline();
	}
	return;
}
//1399-08-10 Behzad Asadi Isfahani as BAI
void GPIO_CONTROL_ActInput(uint8_t	in,uint8_t	out)
{
	bool									enable;
	bool 									turnOn = false;
	uint32_t							start;
	uint32_t							finish;
	RTC_TimeTypeDef 			stime;
	RTC_DateTypeDef 			sdate;
	struct tm 						timeStruct;
	time_t 								currentStamp		= 	0	;
	time_t 								startStamp			=		0	;
	time_t 								finishStamp			=		0	;
	
	if(HAL_RTC_GetTime(&hrtc,&stime,RTC_FORMAT_BIN) == HAL_OK)
	{
		if(HAL_RTC_GetDate(&hrtc,&sdate,RTC_FORMAT_BIN) == HAL_OK)
		{
			//uint16_t ms = ((hrtc.Init.SynchPrediv - stime.SubSeconds) * 1000) / (hrtc.Init.SynchPrediv+1);
			timeStruct.tm_year		=	sdate.Year + 100;  // In fact: 2000 + 18 - 1900
			timeStruct.tm_mday		=	sdate.Date;
			timeStruct.tm_mon 		=	sdate.Month - 1;
			timeStruct.tm_hour		=	stime.Hours;
			timeStruct.tm_min 		=	stime.Minutes;
			timeStruct.tm_sec 		=	stime.Seconds;
			currentStamp			 		= mktime(&timeStruct);
			
			for(uint8_t prog = 1 ; prog <= DEVICE_MONTH_PROG_COUNT ; prog ++)
			{
				if(MEM1_LoadInProgMonth(&enable,prog,in,
					(((uint16_t)sdate.Year	<<	9) | ((uint16_t)sdate.Date	<<	4) |((uint16_t)sdate.Month	<<	0))
					,&start,&finish))
				{
					if(!enable)				{		continue;		}
										
					timeStruct.tm_hour		=	(start	>>	27)	&		0x1F;
					timeStruct.tm_min 		=	(start	>>	21)	&		0x3F;
					timeStruct.tm_sec 		=	(start	>>	15)	&		0x3F;
					startStamp						= mktime(&timeStruct);
					
					timeStruct.tm_hour		=	(finish	>>	27)	&		0x1F;
					timeStruct.tm_min 		=	(finish	>>	21)	&		0x3F;
					timeStruct.tm_sec 		=	(finish	>>	15)	&		0x3F;
					finishStamp						= mktime(&timeStruct);

					if(currentStamp >= startStamp  && currentStamp < finishStamp)
					{
						turnOn = true;
						break;
					}
					//else //if(currentStamp > finishStamp)
					//{
					//	turnOn = false;
					//	//break;
					//}
				}
			}
			if(turnOn && GPIO_CONTROL_GetOutput(out) != GPIO_PIN_SET)
			{
				if(HooshYar_Setting.SHOW.SHOW_GPIO_MESSAGE)
				{
					Monitor_ShowString((uint8_t*)"\n\t\tStart Time ");
					Monitor_ShowString((uint8_t*)asctime(localtime(&startStamp)));
					Monitor_ShowString((uint8_t*)"\n\t\tFinish Time ");
					Monitor_ShowString((uint8_t*)asctime(localtime(&finishStamp)));
				}
				//Set GPIO to HIGH
				GPIO_CONTROL_SetOutput(out);
			}
			if(!turnOn && GPIO_CONTROL_GetOutput(out) != GPIO_PIN_RESET)
			{
				if(HooshYar_Setting.SHOW.SHOW_GPIO_MESSAGE)
				{
					Monitor_ShowString((uint8_t*)"\n\t\tStart Time ");
					Monitor_ShowString((uint8_t*)asctime(localtime(&startStamp)));
					Monitor_ShowString((uint8_t*)"\n\t\tFinish Time ");
					Monitor_ShowString((uint8_t*)asctime(localtime(&finishStamp)));
				}
				//Set GPIO to LOW
				GPIO_CONTROL_ResetOutput(out);
			}
		}
	}
	return ;
}
//1399-08-10 Behzad Asadi Isfahani as BAI
void GPIO_CONTROL_ActOutput(uint8_t out)
{
	bool									enable;
	bool 									turnOn = false;
	uint32_t							start;
	uint32_t							finish;
	RTC_TimeTypeDef 			stime;
	RTC_DateTypeDef 			sdate;
	struct tm 						timeStruct;
	time_t 								currentStamp		= 	0	;
	time_t 								startStamp			=		0	;
	time_t 								finishStamp			=		0	;
	
	
	if(HAL_RTC_GetTime(&hrtc,&stime,RTC_FORMAT_BIN) == HAL_OK)
	{
		if(HAL_RTC_GetDate(&hrtc,&sdate,RTC_FORMAT_BIN) == HAL_OK)
		{
			//uint16_t ms = ((hrtc.Init.SynchPrediv - stime.SubSeconds) * 1000) / (hrtc.Init.SynchPrediv+1);
			timeStruct.tm_year		=	sdate.Year + 100;  // In fact: 2000 + 18 - 1900
			timeStruct.tm_mday		=	sdate.Date;
			timeStruct.tm_mon 		=	sdate.Month - 1;
			timeStruct.tm_hour		=	stime.Hours;
			timeStruct.tm_min 		=	stime.Minutes;
			timeStruct.tm_sec 		=	stime.Seconds;
			currentStamp			 		= mktime(&timeStruct);
			
			for(uint8_t prog = 1 ; prog <= DEVICE_MONTH_PROG_COUNT ; prog ++)
			{
				if(MEM1_LoadOutProgMonth(&enable,prog,out,
					(((uint16_t)sdate.Year	<<	9) | ((uint16_t)sdate.Date	<<	4) |((uint16_t)sdate.Month	<<	0))	
					,&start,&finish))
				{
					if(!enable)				{		continue;		}
					timeStruct.tm_hour		=	(start	>>	27)	&		0x1F;
					timeStruct.tm_min 		=	(start	>>	21)	&		0x3F;
					timeStruct.tm_sec 		=	(start	>>	15)	&		0x3F;
					startStamp						= mktime(&timeStruct);
					
					timeStruct.tm_hour		=	(finish	>>	27)	&		0x1F;
					timeStruct.tm_min 		=	(finish	>>	21)	&		0x3F;
					timeStruct.tm_sec 		=	(finish	>>	15)	&		0x3F;
					finishStamp						= mktime(&timeStruct);
				
					if(currentStamp >= startStamp  && currentStamp < finishStamp)
					{
						turnOn = true;
						break;
					}
					//else //if(currentStamp > finishStamp)
					//{
					//	turnOn = false;
					//	//break;
					//}
				}
			}
			//Monitor_ShowString((uint8_t*)"\n\t\tTime to Turn on\n");
			if(turnOn && GPIO_CONTROL_GetOutput(out) != GPIO_PIN_SET)
			{
				if(HooshYar_Setting.SHOW.SHOW_GPIO_MESSAGE)
				{
					Monitor_ShowString((uint8_t*)"\n\t\tStart Time ");
					Monitor_ShowString((uint8_t*)asctime(localtime(&startStamp)));
					Monitor_ShowString((uint8_t*)"\n\t\tFinish Time ");
					Monitor_ShowString((uint8_t*)asctime(localtime(&finishStamp)));
				}
				//Set GPIO to HIGH
				GPIO_CONTROL_SetOutput(out);
			}
			
			//Monitor_ShowString((uint8_t*)"\n\t\tTime to Turn off\n");
			if(!turnOn && GPIO_CONTROL_GetOutput(out) != GPIO_PIN_RESET)
			{
				if(HooshYar_Setting.SHOW.SHOW_GPIO_MESSAGE)
				{
					Monitor_ShowString((uint8_t*)"\n\t\tStart Time ");
					Monitor_ShowString((uint8_t*)asctime(localtime(&startStamp)));
					Monitor_ShowString((uint8_t*)"\n\t\tFinish Time ");
					Monitor_ShowString((uint8_t*)asctime(localtime(&finishStamp)));
				}
				//Set GPIO to LOW
				GPIO_CONTROL_ResetOutput(out);
			}
		}
	}
	return ;
}

//1399-07-10 Behzad Asadi Isfahani as BAI
uint8_t											name		[BUF_SIZE_DEVICE_IO_NAME] 		= {0};
DEVICE_INPUT_SETTING 				inputCheck;
DEVICE_OUTPUT_SETTING 			outputCheck;
void GPIO_CONTROL(void)
{
	static uint32_t							values = 0;
	
	for(uint8_t out = 0;	out < DEVICE_OUTPUT_COUNT; out ++)
	{
		osDelay(1);
		values = 0;
		memset(&outputCheck,						0,			sizeof(DEVICE_OUTPUT_SETTING));
		memset(&inputCheck,							0,			sizeof(DEVICE_INPUT_SETTING));
		outputCheck.NUMBER 											=	out;
		inputCheck.NAME 												=	name;
		outputCheck.NAME 												=	name;
		MEM1_LoadSettingOutput(&outputCheck);
		if(outputCheck.ENABLE == DEVICE_IO_ENABLE)
		{
			switch(outputCheck.CURRENT_PROGRAM)
			{
				case DEVICE_IO_PROGRAM_MANUAL:
				{
					if(MEM1_LoadProgManual(&values))
					{
						
						if((values & ((uint32_t)0x0001 << outputCheck.NUMBER)) == ((uint32_t)0x0001 << outputCheck.NUMBER))
						{
							if(GPIO_CONTROL_GetOutput(out) != GPIO_PIN_SET)
							{
								//Set GPIO to HIGH
								GPIO_CONTROL_SetOutput(out);
							}
						}
						else
						{
							if(GPIO_CONTROL_GetOutput(out) != GPIO_PIN_RESET)
							{
								//Set GPIO to LOW
								GPIO_CONTROL_ResetOutput(out);
							}
						}
					}
					break;
				}
				case DEVICE_IO_PROGRAM_MONTHLY:
				{
					if(!HooshYar_Setting.UP_DATE_TIME_NU) {continue;}		//TODO:		Do nothing before update time for first time
					GPIO_CONTROL_ActOutput(out);
					break;
				}
				case DEVICE_IO_PROGRAM_INPUT_SIGNAL:
				{
					//if	this Output is connected to an input
					int8_t inputNoRelated = MEM1_ProgInputSignalFindRelation(out);
					if(inputNoRelated == DEVICE_IO_PROGRAM_INPUT_SIGNAL_NO_RELATED)	{		continue;		}
					
					inputCheck.NUMBER = inputNoRelated;
					MEM1_LoadSettingInput(&inputCheck);
					
					if(inputCheck.ENABLE != DEVICE_IO_ENABLE)			{		continue;		}

					switch(inputCheck.CURRENT_PROGRAM)
					{
						case DEVICE_IO_PROGRAM_MANUAL:
						{
							if(MEM1_LoadProgManual(&values))
							{
								if((values & ((uint32_t)0x00010000 << inputCheck.NUMBER)) == ((uint32_t)0x00010000 << inputCheck.NUMBER))
								{
									
									if(GPIO_CONTROL_GetOutput(out) != GPIO_PIN_SET)
									{
										//Set GPIO to HIGH
										GPIO_CONTROL_SetOutput(out);
									}
								}
								else
								{
									if(GPIO_CONTROL_GetOutput(out) != GPIO_PIN_RESET)
									{
										//Set GPIO to LOW
										GPIO_CONTROL_ResetOutput(out);
									}
								}
							}
							break;
						}
						case DEVICE_IO_PROGRAM_MONTHLY:
						{
							if(!HooshYar_Setting.UP_DATE_TIME_NU) {continue;}		//TODO:		Do nothing before update time for first time
							GPIO_CONTROL_ActInput(inputNoRelated,out);
							break;
						}
						case DEVICE_IO_PROGRAM_INPUT_SIGNAL:
						{
							if(GPIO_CONTROL_GetInput(inputNoRelated) == GPIO_PIN_SET)
							{
								if(inputCheck.DIRECTION == DEVICE_IO_PROGRAM_INPUT_SIGNAL_DIR_SAME_AS)
								{
									if(GPIO_CONTROL_GetOutput(out) != GPIO_PIN_SET)
									{
										//Set GPIO to HIGH
										GPIO_CONTROL_SetOutput(out);
									}
								}
								else if(inputCheck.DIRECTION == DEVICE_IO_PROGRAM_INPUT_SIGNAL_DIR_INVERSE)
								{
									if(GPIO_CONTROL_GetOutput(out) != GPIO_PIN_RESET)
									{
										//Set GPIO to LOW
										GPIO_CONTROL_ResetOutput(out);
									}
								}
							}
							else		// == GPIO_PIN_RESET
							{
								if(inputCheck.DIRECTION == DEVICE_IO_PROGRAM_INPUT_SIGNAL_DIR_SAME_AS)
								{
									if(GPIO_CONTROL_GetOutput(out) != GPIO_PIN_RESET)
									{
										//Set GPIO to LOW
										GPIO_CONTROL_ResetOutput(out);
									}
								}
								else if(inputCheck.DIRECTION == DEVICE_IO_PROGRAM_INPUT_SIGNAL_DIR_INVERSE)
								{
									if(GPIO_CONTROL_GetOutput(out) != GPIO_PIN_SET)
									{
										//Set GPIO to HIGH
										GPIO_CONTROL_SetOutput(out);
									}
								}
							}
							break;
						}
					}
					break;
				}
			}
		}
	}
	return;
}

//1399-07-10 Behzad Asadi Isfahani as BAI
void GPIO_CONTROL_TurnOn(void)
{
	//if(HooshYar_Setting.SHOW.SHOW_GPIO_MESSAGE)
	{
		uint8_t tmpp[32]={0};
		getDateTimeToString(NULL,NULL,tmpp);
		Monitor_ShowString((uint8_t*)tmpp);
		Monitor_ShowString((uint8_t*)"\n\tGPIO TurnOn...\n");
	}
	
	HAL_GPIO_WritePin(DO6_GPIO_Port,DO6_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(DO7_GPIO_Port,DO7_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(DO16_GPIO_Port,DO16_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(DO17_GPIO_Port,DO17_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(DO1B_GPIO_Port,DO1B_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(DO1C_GPIO_Port,DO1C_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(DO1D_GPIO_Port,DO1D_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(DO1A_GPIO_Port,DO1A_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(DO19_GPIO_Port,DO19_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(DO18_GPIO_Port,DO18_Pin,GPIO_PIN_SET);
	osDelay(5000);
	HAL_GPIO_WritePin(DO6_GPIO_Port,DO6_Pin,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DO7_GPIO_Port,DO7_Pin,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DO16_GPIO_Port,DO16_Pin,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DO17_GPIO_Port,DO17_Pin,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DO1B_GPIO_Port,DO1B_Pin,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DO1C_GPIO_Port,DO1C_Pin,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DO1D_GPIO_Port,DO1D_Pin,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DO1A_GPIO_Port,DO1A_Pin,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DO19_GPIO_Port,DO19_Pin,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DO18_GPIO_Port,DO18_Pin,GPIO_PIN_RESET);
	
	Monitor_ShowString((uint8_t*)"\n\tGPIO TurnOff...\n");	
	
	osDelay(5000);

	return ;

}
//1399-08-10 Behzad Asadi Isfahani as BAI



//1399-08-10 Behzad Asadi Isfahani as BAI



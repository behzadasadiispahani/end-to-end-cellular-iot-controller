
#include "gsm.h"

///////////////////////////////////////////////////

///////////////////////////////////////////////////

//1399-05-22 Behzad Asadi Isfahani as BAI
void GSM_ParamReset(void)
{
	
	memset((GSM_CONFIG*)&SIM808_CONFIG,0,sizeof(GSM_CONFIG));
	/////////////////////////////////////////
	memset((INTERNET_PACKET*)&InternetPacket,0,sizeof(INTERNET_PACKET));
	/////////////////////////////////////////
	SIM808_Init_Step = GSM_INIT_AT;
	/////////////////////////////////////////
	Internet_Connection = GSM_INTERNET_CONNECTION_INIT;
	/////////////////////////////////////////
	GSM_HttpReceiveReset();
	/////////////////////////////////////////
	return;
}

//1399-05-25 Behzad Asadi Isfahani as BAI
void GSM_HardwareSleep(void)
{
	SIMCOM_SIM808_HardwareSleep();
	return;
}

//1399-05-25 Behzad Asadi Isfahani as BAI
void GSM_HardwareWakeup(void)
{
	SIMCOM_SIM808_HardwareWakeup();
	return;
}

//1399-04-30 Behzad Asadi Isfahani as BAI
void GSM_HardwareReset(void)
{
	HooshYar_Setting.WAS_DEVICE_INITED = false;
	SIMCOM_SIM808_HardwareReset();
	return;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void GSM_HardwarePowerOn(void)
{
	HooshYar_Setting.WAS_DEVICE_INITED = false;
	SIMCOM_SIM808_HardwarePowerOn();
	return;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void GSM_ReadStatus(void)
{
	switch(SIM808_Init_Step)
	{
		case GSM_INIT_AT:
			if(SIMCOM_SIM808_AT()){		SIM808_Init_Step++;		}
		break;
			
		case GSM_INIT_NET_REG_STAT:
			SIM808_CONFIG.NET_REG_STAT_NU = SIMCOM_SIM808_NetRegisterStatus();
			if(SIM808_CONFIG.NET_REG_STAT_NU)				{		SIM808_Init_Step++;		}
		break;
			
		case GSM_INIT_FUNCTIONALITY:
			SIM808_CONFIG.CFUN_STAT_NU  = SIMCOM_SIM808_Functionality();
			if(SIM808_CONFIG.CFUN_STAT_NU)					{		SIM808_Init_Step++;		}
		break;
		
		case GSM_INIT_BATTERY_STATUS:
			SIM808_CONFIG.BATT_STAT_NU  = SIMCOM_SIM808_BatteryStatus();
			if(SIM808_CONFIG.BATT_STAT_NU)					{		SIM808_Init_Step++;		}
		break;
			
		case GSM_INIT_ACTIVITY_STATUS:
			SIM808_CONFIG.ACTIVITY_STAT_NU = SIMCOM_SIM808_ActivityStatus();
			if(SIM808_CONFIG.ACTIVITY_STAT_NU)				{		SIM808_Init_Step++;		}
		break;
			
		case GSM_INIT_ECHARGE_STATUS:
			if(!SIM808_CONFIG.ECHARGE_STAT_NU)				{		SIM808_CONFIG.ECHARGE_STAT_NU = SIMCOM_SIM808_EChargeStatus();		}
			if(SIM808_CONFIG.ECHARGE_STAT_NU)				{		SIM808_Init_Step++;		}
		break;
		
		case GSM_INIT_LOCAL_RATE:
			if(!SIM808_CONFIG.LOCAL_RATE_NU)					{		SIM808_CONFIG.LOCAL_RATE_NU = SIMCOM_SIM808_LocalRate();		}
			if(SIM808_CONFIG.LOCAL_RATE_NU)					{		SIM808_Init_Step++;		}
		break;
		
		case GSM_INIT_CURRENT_CALL_LIST:
			if(!SIM808_CONFIG.CURR_CALL_LIST_NU)			{		SIM808_CONFIG.CURR_CALL_LIST_NU = SIMCOM_SIM808_CurrentCallList();		}
			if(SIM808_CONFIG.CURR_CALL_LIST_NU)			{		SIM808_Init_Step++;		}
		break;
		
		case GSM_INIT_CHAR_SET:
			if(!SIM808_CONFIG.CHAR_SET_NU)						{		SIM808_CONFIG.CHAR_SET_NU = SIMCOM_SIM808_CharSet();		}
			if(SIM808_CONFIG.CHAR_SET_NU)						{		SIM808_Init_Step++;		}
		break;

		case GSM_INIT_ID_INFO:
			if(!SIM808_CONFIG.ID_INFO_NU) 						{		SIM808_CONFIG.ID_INFO_NU = SIMCOM_SIM808_ID_Info();		}
			if(SIM808_CONFIG.ID_INFO_NU) 						{		SIM808_Init_Step++;		}
		break;

		case GSM_INIT_ID_SOFTWARE:
			if(!SIM808_CONFIG.ID_SOFTWARE_NU) 				{		SIM808_CONFIG.ID_SOFTWARE_NU = SIMCOM_SIM808_ID_Software();		}
			if(SIM808_CONFIG.ID_SOFTWARE_NU) 				{		SIM808_Init_Step++;		}
		break;	

		case GSM_INIT_IMEI:
			if(!SIM808_CONFIG.IMEI_NU) 						{		SIM808_CONFIG.IMEI_NU = SIMCOM_SIM808_IMEI();		}
			if(SIM808_CONFIG.IMEI_NU) 						{		SIM808_Init_Step++;		}
		break;

		case GSM_INIT_SIGNAL_QUALITY:
			SIM808_CONFIG.SIGNAL_QUALITY_NU = SIMCOM_SIM808_SignalQuality();
			if(SIM808_CONFIG.SIGNAL_QUALITY_NU)		{		SIM808_Init_Step++;		}
		break;

		case GSM_INIT_OP_NAME:
			SIM808_CONFIG.OP_NAME_NU = SIMCOM_SIM808_OperatorName();
			if(SIM808_CONFIG.OP_NAME_NU)					{		SIM808_Init_Step++;		}
		break;	
			
		case GSM_INIT_TEMPERATURE:
			SIM808_CONFIG.TEMPERATURE_NU = SIMCOM_SIM808_QueryTemperature();
			if(SIM808_CONFIG.TEMPERATURE_NU)			{		SIM808_Init_Step++;		}
		break;
			
		case GSM_INIT_FINISHED:
			
		break;
	}
	
	return;
}

//1399-05-18 Behzad Asadi Isfahani as BAI
bool GSM_DisconnectFromInternet(void)
{
	static uint32_t tmrExec = 0;
	//static uint32_t tmrQuery = 0;
	static uint32_t tmrDelay = 1000;
	
	
	Internet_Connection = GSM_INTERNET_CONNECTION_DISCONNECTING;
	//if(HAL_GetTick() - tmrQuery >= 2000)
	//{
		SIMCOM_SIM808_Query_Bearer_IP_Base_Settings();
		if(HooshYar_Setting.SHOW.SHOW_GSM_DEBUG)
		{
			Monitor_ShowNewline();
			Monitor_ShowDateTime();
			Monitor_ShowString((uint8_t*)"\tQuery Bearer");
			Monitor_ShowNewline();
		}
		//tmrQuery = HAL_GetTick();
	//}
	switch(Internet_Connection)
	{
		case GSM_INTERNET_CONNECTION_DISCONNECTED:
			return true;
		case GSM_INTERNET_CONNECTION_CONNECTING:
		case GSM_INTERNET_CONNECTION_CONNECTED:
		case GSM_INTERNET_CONNECTION_INIT:
		case GSM_INTERNET_CONNECTION_INIT_NTP_SERVER_DONE:
		case GSM_INTERNET_CONNECTION_INIT_NTP_SERVER:
		case GSM_INTERNET_CONNECTION_INIT_NTP_SERVER_CID:
		case GSM_INTERNET_CONNECTION_INIT_DONE:
		//////////////////////////////////////////////////
		case GSM_INTERNET_CONNECTION_DISCONNECTING:
			//if(SIM808_CONFIG.CNTP_STAT_NU && SIM808_CONFIG.CNTP_STAT[0] == '1' && SIM808_CONFIG.BEARER_SETTING.stat != '3')
			//{}
			if(HAL_GetTick() - tmrExec >= tmrDelay)
			{
				SIMCOM_SIM808_Close_Bearer_IP_Base_Settings();
				tmrDelay = 10 * 1000;
				tmrExec = HAL_GetTick();
			}
			if(SIM808_CONFIG.BEARER_SETTING.stat == '3')
			{
				Internet_Connection = GSM_INTERNET_CONNECTION_DISCONNECTED;
				tmrExec = 0;
				//tmrQuery = 0;
				tmrDelay = 1000;				
				if(HooshYar_Setting.SHOW.SHOW_GSM_DEBUG)
				{
					Monitor_ShowNewline();
					Monitor_ShowDateTime();
					Monitor_ShowString((uint8_t*)"\tClosed Bearer\n");
				}
				return true;
			}
		break;
		//////////////////////////////////////////////////	
	}
	return false;
}
//1399-05-18 Behzad Asadi Isfahani as BAI
bool GSM_ConnectToInternet(void)
{
	static uint32_t tmrExec = 0;
	static uint32_t tmrQuery = 0;
	static uint32_t tmrDelay = 1000;
	switch(Internet_Connection)
	{
		case GSM_INTERNET_CONNECTION_INIT:
			if(!SIM808_CONFIG.NET_REG_STAT_NU)			{		return false;		}
			//if(HAL_GetTick() - tmrQuery >= 4000)
			//{
			if(SIMCOM_SIM808_Query_Bearer_IP_Base_Settings() && SIM808_CONFIG.BEARER_SETTING.stat == '1'){
				SIM808_CONFIG.HTTPTERM_NU = SIMCOM_SIM808_Http_Terminate();
				SIMCOM_SIM808_Close_Bearer_IP_Base_Settings();
			}
			SIM808_CONFIG.BEARER_SETTING_NU = SIMCOM_SIM808_Get_Bearer_IP_Base_Settings();
			if(SIM808_CONFIG.BEARER_SETTING_NU)		{			Internet_Connection++;		}
				//tmrQuery = HAL_GetTick();
			//}
		return false;
		/////////////////////////////////////////////
		case GSM_INTERNET_CONNECTION_INIT_NTP_SERVER:
			if(SIMCOM_SIM808_Set_NTP_URL())	{			Internet_Connection++;		}
		return false;
		/////////////////////////////////////////////
		case GSM_INTERNET_CONNECTION_INIT_NTP_SERVER_CID:
			if(SIMCOM_SIM808_Set_Bearer_Profile_ID_TO_NTP()){			Internet_Connection++;		}
		return false;
		/////////////////////////////////////////////
		case GSM_INTERNET_CONNECTION_INIT_NTP_SERVER_DONE:
			Internet_Connection = GSM_INTERNET_CONNECTION_INIT_DONE;
		//break;
		/////////////////////////////////////////////
		case GSM_INTERNET_CONNECTION_INIT_DONE:
			Internet_Connection = GSM_INTERNET_CONNECTION_CONNECTING;
		//break;
		/////////////////////////////////////////////
		case GSM_INTERNET_CONNECTION_CONNECTING:
			if(!SIM808_CONFIG.BEARER_SETTING_NU)			{		Internet_Connection = GSM_INTERNET_CONNECTION_INIT; 		return false;		}
			if(!SIM808_CONFIG.NET_REG_STAT_NU) 				{		return false;		}
			if(HooshYar_Setting.EQUEP_GSM_BAT_CHARGE_CONTROL_ENABLE && SIM808_CONFIG.BATT_STAT.bcl < 70) 
			{
				if(HooshYar_Setting.SHOW.SHOW_GSM_DEBUG)
				{
					Monitor_ShowNewline();
					Monitor_ShowDateTime();
					Monitor_ShowChar('\t');
					Monitor_ShowString((uint8_t*) "No Enough Battery Current, Please wait to charge.");
					Monitor_ShowNewline();
				}
				return false;	
			}
			if((HAL_GetTick() - tmrExec >= tmrDelay) && SIM808_CONFIG.BEARER_SETTING_NU && SIM808_CONFIG.BEARER_SETTING.stat == '3')//SIM808_CONFIG.BEARER_SETTING.stat == '2' ||
			{
					SIMCOM_SIM808_Open_Bearer_IP_Base_Settings();				
					if(HooshYar_Setting.SHOW.SHOW_GSM_DEBUG)
					{
						Monitor_ShowNewline();
						Monitor_ShowDateTime();
						Monitor_ShowString((uint8_t*)"\tOpening Bearer");
						Monitor_ShowNewline();
					}
					tmrExec= HAL_GetTick();
					tmrDelay = 85 * 1000;
			}
			if((HAL_GetTick() - tmrQuery >= 2000) && (SIM808_CONFIG.BEARER_SETTING_NU))
			{
				SIMCOM_SIM808_Query_Bearer_IP_Base_Settings();
				if(HooshYar_Setting.SHOW.SHOW_GSM_DEBUG)
				{
					Monitor_ShowNewline();
					Monitor_ShowDateTime();
					Monitor_ShowString((uint8_t*)"\tQuery Bearer");
					Monitor_ShowNewline();
				}
				tmrQuery = HAL_GetTick();
			}
			if(SIM808_CONFIG.BEARER_SETTING_NU && SIM808_CONFIG.BEARER_SETTING.stat == '1')
			{
				tmrExec = 0;
				tmrDelay = 1000;
				tmrQuery = 1000;
				Internet_Connection = GSM_INTERNET_CONNECTION_CONNECTED;
				return true;
			}
		break;
		/////////////////////////////////////////////
		case GSM_INTERNET_CONNECTION_CONNECTED:				
				if(HooshYar_Setting.SHOW.SHOW_GSM_DEBUG)
				{
					Monitor_ShowNewline();
					Monitor_ShowDateTime();
					Monitor_ShowString((uint8_t*)"\tOpened Bearer");
					Monitor_ShowNewline();
				}
			return true;
		/////////////////////////////////////////////
		case GSM_INTERNET_CONNECTION_DISCONNECTING:
			
		break;
		case GSM_INTERNET_CONNECTION_DISCONNECTED:	
			Internet_Connection = GSM_INTERNET_CONNECTION_INIT_DONE;
		break;
		
	}
	return false;
}
//1399-05-18 Behzad Asadi Isfahani as BAI
void GSM_UpdateTimeReset(void)
{	
	SIM808_CONFIG.CLOCK_NU = false;
	SIM808_CONFIG.CNTP_STAT_NU = false ;
	SIM808_CONFIG.CNTP_STAT[0] = 0;
	SIM808_CONFIG.CNTP_STAT[1] = 0;
	return;
}
//1399-05-18 Behzad Asadi Isfahani as BAI
bool GSM_UpdateTime(void)
{
	if(SIM808_CONFIG.CLOCK_NU)
	{
		GSM_UpdateTimeReset();
		//
		if(HAL_RTC_GetTime(&hrtc,(RTC_TimeTypeDef*)&HooshYar_Setting.LAST_UPDATE_TIME,RTC_FORMAT_BIN) != HAL_OK)
		{		memset((void*)&HooshYar_Setting.LAST_UPDATE_TIME,0,sizeof(RTC_TimeTypeDef));	}
		
		if(HAL_RTC_GetDate(&hrtc,(RTC_DateTypeDef*)&HooshYar_Setting.LAST_UPDATE_DATE,RTC_FORMAT_BIN) != HAL_OK)
		{		memset((void*)&HooshYar_Setting.LAST_UPDATE_DATE,0,sizeof(RTC_DateTypeDef));	}
		
		return true;
	}
	if(SIM808_CONFIG.BEARER_SETTING_NU && SIM808_CONFIG.BEARER_SETTING.stat == '1')
	{
		static uint32_t tmr = 0;
		if((HAL_GetTick() - tmr > 15000) && !SIM808_CONFIG.CNTP_STAT_NU && SIM808_CONFIG.CNTP_STAT[0] != '1')
		{
			if(SIM808_CONFIG.HTTPINIT_NU) {			SIMCOM_SIM808_Http_Terminate();			}
			
			if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
			{
				Monitor_ShowNewline();
				Monitor_ShowDateTime();
				Monitor_ShowString((uint8_t*)"\tGet NTP");
				Monitor_ShowNewline();
			}
			SIMCOM_SIM808_Get_NTP(NULL);
			
			tmr = HAL_GetTick();
		}
	}
	if(SIM808_CONFIG.CNTP_STAT_NU && SIM808_CONFIG.CNTP_STAT[0] == '1')
	{
		SIMCOM_SIM808_Get_Clock(NULL);
	}
	return false;
}
//1399-05-18 Behzad Asadi Isfahani as BAI
bool GSM_HttpTransmitReceive(void)
{
	//Code Removed...
	return false;
}
//1399-05-23 Behzad Asadi Isfahani as BAI
void GSM_HttpReceiveReset(void)
{
	SIM808_CONFIG.HTTPINIT_NU = false;
	//SIM808_CONFIG.HTTPPARA_NU = false;
	SIM808_CONFIG.HTTPDATA_NU = false;
	SIM808_CONFIG.HTTPACTP_NU = false;
	SIM808_CONFIG.HTTPACTG_NU = false;
	SIM808_CONFIG.HTTPREAD_NU = false;
	SIM808_CONFIG.HTTPRDFD_NU = false;
	SIM808_CONFIG.HTTPTERM_NU = false;
	HooshYar_Setting.IS_DEVICE_TRANSMITING = false;

	return;
}
//1399-09-06 Behzad Asadi Isfahani as BAI

//1399-09-06 Behzad Asadi Isfahani as BAI




#include "hooshyar.h"

volatile GSM_CONFIG 							SIM808_CONFIG;
volatile GSM_INIT_STEP 						SIM808_Init_Step = GSM_INIT_AT;
volatile uint8_t									BluetootCheckStep = 0;
volatile GSM_INTERNET_CONNECTION 	Internet_Connection = GSM_INTERNET_CONNECTION_INIT;
volatile HOOSHYAR_SETTING 				HooshYar_Setting;
volatile INTERNET_PACKET 					InternetPacket;
volatile BLUETOOTH_PACKET					BluetoothPacket;

void HOOSHYAR_Init(void )
{
	////////////////////////////////
	memset((HOOSHYAR_SETTING*)&HooshYar_Setting,0,sizeof(HOOSHYAR_SETTING));
	//HooshYar_Setting.Device_Bluetooth.DEVTYPE_NU = false;
	GSM_ParamReset();
	Internet_Connection = GSM_INTERNET_CONNECTION_INIT;
	BluetootCheckStep = 0;
	////////////////////////////////	
	if(false)
	{
		MEM1_DefaultEventMemory();
	}
	if(false)
	{
		MEM1_SetDefaultValues();
	}
	if(false)
	{
		Monitor_ShowString((uint8_t*)"\nSetting default \n");
		Monitor_ShowString((uint8_t*)"\nEreasing Memory Chip\n");
		osDelay(3000);
		while(!MEM1_Default()) { MX_IWDG_Refresh(); osDelay(1000);	Monitor_ShowChar('.');}
		Monitor_ShowString((uint8_t*)"\nSetting default was finished\n");
	}
	/////////////////////////////////////////////////////////////////////
	while(!MEM1_Init())
	{
		Monitor_ShowNewline();
		Monitor_ShowDateTime();
		Monitor_ShowString((uint8_t*) "No Memory Detected");
		osDelay(1000);
	}
		
	if(false)
	{
		SHOW_DEBUG_MESSAGE_SETTING show;
		show.SHOW_GSM_DEBUG = false;
		show.SHOW_GSM_MESSAGE = true;
		show.SHOW_GSM_TRANSMIT_DEBUG = false;
		show.SHOW_GSM_TRANSMIT_MESSAGE = false;
		show.SHOW_GSM_SCANPORT_DEBUG = true;
		show.SHOW_GSM_SCANPORT_MESSAGE = true;
		show.SHOW_HTTP_DEBUG = false;
		show.SHOW_HTTP_MESSAGE = true;
		
		show.SHOW_INTERPRET_DEBUG = true;
		show.SHOW_INTERPRET_MESSAGE = true;
		show.SHOW_GPIO_DEBUG = false;
		show.SHOW_GPIO_MESSAGE = true;
		show.SHOW_MEM1_DEBUG = false;
		show.SHOW_MEM1_MESSAGE = true;
		show.SHOW_MEM2_DEBUG = false;
		show.SHOW_MEM2_MESSAGE = true;
		
		MEM1_SaveSettingShow(&show);
	}

	////////////////////////////////
	MEM1_FindReadWritePosition();

	HooshYar_Setting.UP_STAMP = getTimeStampOf(NULL,NULL);
	time_t tt = (time_t)(HooshYar_Setting.UP_STAMP /1000);
	Monitor_ShowString((uint8_t*) asctime(localtime((time_t*)&tt)));
		//MEM1_SaveEventStart(HooshYar_Setting.UP_STAMP);
	/////////////////////////////////////////////////////////////////////
	memcpy((uint8_t*)HooshYar_Setting.DEVICE_TYPE,"HOOSHYAR_DEVICE_V3",strlen("HOOSHYAR_DEVICE_V3")>URL_BUF_END?URL_BUF_END:strlen("HOOSHYAR_DEVICE_V3"));
	/////////////////////////////////////	
	
	HooshYar_Setting.DIRECT_DEBUG_TO_WIFI = false;
	HooshYar_Setting.DIRECT_DEBUG_TO_BLUETOOTH = false;
	/////////////////////////////////////////////////////////////////////
	HooshYar_Setting.EQUEP_GSM_ENABLE = true;
	HooshYar_Setting.EQUEP_GSM_BAT_CHARGE_CONTROL_ENABLE = false;
	HooshYar_Setting.EQUEP_GSM_BAT_CHARGE_CONTROL_MIN_PERCENT = 75;
	HooshYar_Setting.EQUEP_GSM_BAT_CHARGE_CONTROL_MAX_PERCENT = 90;
	
	
	HooshYar_Setting.EQUEP_WIFI_ENABLE = false;
	/////////////////////////////////////////////////////////////////////
	if(false)
	{
		//memset((uint8_t*)HooshYar_Setting.Device_Bluetooth.HOST_NAME, 		0 , BUF_SIZE_BT_HOST_NAME);
		//memset((uint8_t*)HooshYar_Setting.Device_Bluetooth.HOST_ADDRESS, 	0 , BUF_SIZE_BT_HOST_NAME);
		uint8_t				name[BUF_SIZE_BT_HOST_NAME] = {0};
		uint8_t				pass[BUF_SIZE_BT_HOST_PASS] = {0};
		uint8_t				mac [BUF_SIZE_BT_HOST_SERIAL] = {0};
		uint32_t			inter 	= 0;
		bool					enable 	= false;
		if(MEM1_LoadSettingBt(&enable,&inter,mac,name,pass))
		{
			
		}
	}
	
	/////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////
	//GSM_HttpInitPacket();
	
	//GSM_HardwarePowerOn();
	osDelay(10);
	MEM1_ShowSetting();
	//MEM1_IsDeviceEnabled();
	//MEM1_IsHwServerEnabled();
	//MEM1_IsAndroidServerEnabled();
	//MEM1_IsNtpServerEnabled();
	//MEM1_IsGpsEnabled();
	//MEM1_IsSmsEnabled();
	//MEM1_IsBtEnabled();
	//MEM1_IsWiFiEnabled();
	//MEM1_IsInstalled();

	osDelay(10);
	
}
void HOOSHYAR_ShowParams(void)
{
	
	Monitor_ShowString((uint8_t*)"\n!!****!!****!!****!!****!!****!!****!!****!!****!!\n");
	Monitor_ShowString((uint8_t*)"\n                  GSM Parameters                  \n");
	Monitor_ShowString((uint8_t*)"\n!!****!!****!!****!!****!!****!!****!!****!!****!!\n\n");
	
	uint8_t tmpp[128]={0};
	uint8_t dateTimetmp[32]={0};
	//getDateTimeToString((RTC_DateTypeDef*)&HooshYar_Setting.UP_DATE,(RTC_TimeTypeDef *)&HooshYar_Setting.UP_TIME,dateTimetmp);
	//sprintf((char*)tmpp,"\n\tUP Time from\t\t\t\t%s\n",dateTimetmp);
	time_t stmp = (HooshYar_Setting.UP_STAMP/1000);
	sprintf((char*)tmpp,"\n\tUP Time from\t\t\t\t%s\n",asctime(localtime(&stmp)));
	Monitor_ShowNewline();
	Monitor_ShowDateTime();
	Monitor_ShowString((uint8_t*)tmpp);
	
	memset(dateTimetmp,0,32);
	getDateTimeToString((RTC_DateTypeDef*)&HooshYar_Setting.LAST_UPDATE_DATE,(RTC_TimeTypeDef *)&HooshYar_Setting.LAST_UPDATE_TIME,dateTimetmp);
	sprintf((char*)tmpp,"\n\tLast Time NTP Updated\t\t%s\n",dateTimetmp);
	Monitor_ShowString((uint8_t*)tmpp);
	
	
	memset(tmpp,0,128);
	sprintf((char*)tmpp,"\n\tDEVICE SERIAL (%s)\n",HooshYar_Setting.DEVICE_SERIAL);
	Monitor_ShowString((uint8_t*)tmpp);
	
	memset(tmpp,0,128);
	sprintf((char*)tmpp,"\n\tID Info (%s)\n",SIM808_CONFIG.ID_INFO);
	Monitor_ShowString((uint8_t*)tmpp);
	
	memset(tmpp,0,128);
	sprintf((char*)tmpp,"\n\tID Software (%s)\n",SIM808_CONFIG.ID_SOFTWARE);
	Monitor_ShowString((uint8_t*)tmpp);
	
	memset(tmpp,0,128);
	sprintf((char*)tmpp,"\n\tID IMEI (%s)\n",SIM808_CONFIG.IMEI);
	Monitor_ShowString((uint8_t*)tmpp);
	
	memset(tmpp,0,128);
	sprintf((char*)tmpp,"\n\tOperator name (%s)\n",SIM808_CONFIG.OP_NAME);
	Monitor_ShowString((uint8_t*)tmpp);
	
	switch(SIM808_CONFIG.NET_REG_STAT.n)
	{
		case '0':	{Monitor_ShowString((uint8_t*)"\n\tDisable Net Reg URC\n"); break;}
		case '1':	{Monitor_ShowString((uint8_t*)"\n\tEnable Net Reg URC\n"); break;}
		case '2':	{Monitor_ShowString((uint8_t*)"\n\tEnable Net Reg & Loc Info URC\n"); break;}
	}
	switch(SIM808_CONFIG.NET_REG_STAT.stat)
	{
		case '0':	{Monitor_ShowString((uint8_t*)"\n\tNot Registered, Not Searching"); break;}
		case '1':	{Monitor_ShowString((uint8_t*)"\n\tHome Net Registered"); break;}
		case '2':	{Monitor_ShowString((uint8_t*)"\n\tNot registered, Searching"); break;}
		case '3':	{Monitor_ShowString((uint8_t*)"\n\tRegistration denied"); break;}
		case '4':	{Monitor_ShowString((uint8_t*)"\n\tUnknown Net"); break;}
		case '5':	{Monitor_ShowString((uint8_t*)"\n\tRoaming Registered"); break;}
	}
	memset(tmpp,0,128);
	sprintf((char*)tmpp,"\t(%04X,%04X)\n",SIM808_CONFIG.NET_REG_STAT.lac,SIM808_CONFIG.NET_REG_STAT.ci);
	Monitor_ShowString((uint8_t*)tmpp);
	
	memset(tmpp,0,128);
	sprintf((char*)tmpp,"\n\tSignal Quality (%u,",SIM808_CONFIG.SIGNAL_QUALITY);
	Monitor_ShowString((uint8_t*)tmpp);
	
	if(SIM808_CONFIG.SIGNAL_QUALITY < 2)																								{		Monitor_ShowString((uint8_t*)"LOST Signal)\n");			}
	else if(SIM808_CONFIG.SIGNAL_QUALITY >= 2  && SIM808_CONFIG.SIGNAL_QUALITY <=9) 		{		Monitor_ShowString((uint8_t*)"Marginal Signal)\n");	}
	else if(SIM808_CONFIG.SIGNAL_QUALITY >= 10 && SIM808_CONFIG.SIGNAL_QUALITY <=14)		{		Monitor_ShowString((uint8_t*)"Ok Signal)\n"); 				}
	else if(SIM808_CONFIG.SIGNAL_QUALITY >= 15 && SIM808_CONFIG.SIGNAL_QUALITY <=19)		{		Monitor_ShowString((uint8_t*)"Good Signal)\n"); 			}
	else if(SIM808_CONFIG.SIGNAL_QUALITY >= 20 && SIM808_CONFIG.SIGNAL_QUALITY <=30)		{		Monitor_ShowString((uint8_t*)"Excellent Signal)\n"); }
	else if(SIM808_CONFIG.SIGNAL_QUALITY == 99)																		{		Monitor_ShowString((uint8_t*)"Not Known/Not Detectable Signal)\n"); }
	
	switch(SIM808_CONFIG.CFUN_STAT)
	{
		case '0':					Monitor_ShowString((uint8_t*)"\n\tMinimum functionality\n");					break;
		case '1':					Monitor_ShowString((uint8_t*)"\n\tFull functionality\n");					break;
		case '4':					Monitor_ShowString((uint8_t*)"\n\tDisable phone both transmit and receive RF circuits\n");					break;
	}
	
	Monitor_ShowString((uint8_t*)"\n\tActivity Status (");
	
	if(SIM808_CONFIG.ACTIVITY_STAT== '0'){  Monitor_ShowString((uint8_t*)"Ready)\n");}
	else if(SIM808_CONFIG.ACTIVITY_STAT == '2'){  Monitor_ShowString((uint8_t*)"Unknown)\n");}
	else if(SIM808_CONFIG.ACTIVITY_STAT == '3'){  Monitor_ShowString((uint8_t*)"Ringing)\n");}
	else if(SIM808_CONFIG.ACTIVITY_STAT == '4'){  Monitor_ShowString((uint8_t*)"Call in progress)\n");}
	
	switch(SIM808_CONFIG.BATT_STAT.bcs)
	{
		case '0':					Monitor_ShowString((uint8_t*)"\n\tME is not charging\n");					break;
		case '1':					Monitor_ShowString((uint8_t*)"\n\tME is charging\n");					break;
		case '2':					Monitor_ShowString((uint8_t*)"\n\tCharging has finished\n");					break;
	}
	
	memset(tmpp,0,128);
	sprintf((char*)tmpp,"\n\tBattery connection level (%u%%)\n",SIM808_CONFIG.BATT_STAT.bcl);
	Monitor_ShowString((uint8_t*)tmpp);
	
	memset(tmpp,0,128);
	sprintf((char*)tmpp,"\n\tBattery voltage (%02.3f V)\n",((float)SIM808_CONFIG.BATT_STAT.voltage)/1000);
	Monitor_ShowString((uint8_t*)tmpp);
	
	memset(tmpp,0,128);
	sprintf((char*)tmpp,"\n\tTemperature (%02.3f C)\n",((float)SIM808_CONFIG.TEMPERAURE)/100);
	Monitor_ShowString((uint8_t*)tmpp);
	
	memset(tmpp,0,128);
	sprintf((char*)tmpp,"\n\tBaud rate (%u)\n",SIM808_CONFIG.LOCAL_RATE);
	Monitor_ShowString((uint8_t*)tmpp);

	memset(tmpp,0,128);
	sprintf((char*)tmpp,"\n\tCharset (%s)\n",SIM808_CONFIG.CHAR_SET);
	Monitor_ShowString((uint8_t*)tmpp);
	
	Monitor_ShowString((uint8_t*)"\n\n!!****!!****!!****!!****!!****!!****!!****!!****!!\n");
	return;
}

//1389-05-20 Behzad Asadi Isfahani as BAI
bool HOOSHYAR_Convert_DoubleToByteCopy(double number, uint8_t* buf, uint16_t bufSize)
{
	uint16_t z = sizeof(double);
	if(bufSize < z ) {return false ;}
	memset(buf,0,bufSize);
	
	memcpy(buf,&number,z);
	return true;
}

//1389-05-20 Behzad Asadi Isfahani as BAI
bool HOOSHYAR_Convert_FloatToByteCopy(float number,uint8_t* buf, uint16_t bufSize)
{
	uint16_t z = sizeof(float);
	if(bufSize < z) {return false;}
	memset(buf,0,bufSize);
	
	memcpy(buf,&number,z);
	return true;
}
//1389-05-20 Behzad Asadi Isfahani as BAI
bool HOOSHYAR_Convert_DoubleToByte(double number, uint8_t* buf, uint16_t bufSize)
{
	uint16_t z = sizeof(double);
	if(bufSize < z ) {return false;}
	memset(buf,0,bufSize);
	
	uint8_t * pt = (uint8_t*) & number;
	uint16_t idx=0;
	for(idx = 0; idx < z; idx++)	{		buf[idx] = pt[idx];	}
	
	return true;
}
//1389-05-20 Behzad Asadi Isfahani as BAI
bool HOOSHYAR_Convert_FloatToByte(float number,uint8_t* buf, uint16_t bufSize)
{
	Monitor_ShowHex(buf,bufSize);
	uint16_t z = sizeof(float);
	if(bufSize < z ) {return false;}
	memset(buf,0,bufSize);
	
	uint8_t * pt = (uint8_t*) & number;
	uint16_t idx=0;
	for(idx = 0; idx < z; idx++)	{		buf[idx] = pt[idx];	}
	Monitor_ShowHex(buf,bufSize);
	return true;
}
//1389-05-20 Behzad Asadi Isfahani as BAI
bool HOOSHYAR_Convert_ByteToDouble(double* number,uint8_t* buf, uint16_t bufSize)
{
	uint16_t z = sizeof(double);
	if(bufSize < z ) {return false;}
	
	*number = *(double*)buf;
	return true;
}
//1389-05-20 Behzad Asadi Isfahani as BAI
bool HOOSHYAR_Convert_ByteToFloat(float* number,uint8_t* buf, uint16_t bufSize)
{
	uint16_t z = sizeof(float);
	if(bufSize < z ) {return false;}
	
	*number = *(float*)buf;
	return true;
}
//1389-05-20 Behzad Asadi Isfahani as BAI
bool HOOSHYAR_Convert_UInt16ToByte(uint16_t number,uint8_t* buf, uint16_t bufSize)
{
	uint16_t z = sizeof(uint16_t);
	if(bufSize < z ) {return false;}
	memset(buf,0,z);
	
	buf[0] = (uint8_t) number;
	buf[1] = (uint8_t) (number >> (z*8/2));
	
	return true;
}
//1389-05-20 Behzad Asadi Isfahani as BAI
bool HOOSHYAR_Convert_UInt32ToByte(uint32_t number,uint8_t* buf, uint16_t bufSize)
{
	uint16_t z = sizeof(uint32_t);
	if(bufSize < z ) {return false;}
	memset(buf,0,z);
	
	uint16_t l = (uint16_t) number;
	uint16_t h = (uint16_t) (number>>(z*8/2));
	uint16_t idx = 0;
	HOOSHYAR_Convert_UInt16ToByte(l,&buf[idx],z/2);
	idx+=z/2;
	HOOSHYAR_Convert_UInt16ToByte(h,&buf[idx],z/2);
	
	return true;
}
//1389-05-20 Behzad Asadi Isfahani as BAI
bool HOOSHYAR_Convert_UInt64ToByte(uint64_t number,uint8_t* buf, uint16_t bufSize)
{
	uint16_t z = sizeof(uint64_t);
	if(bufSize < z ) {return false;}
	memset(buf,0,z);
	
	uint32_t l = (uint32_t) number;
	uint32_t h = (uint32_t) (number>>(z*8/2));
	uint16_t idx = 0;
	HOOSHYAR_Convert_UInt32ToByte(l,&buf[idx],z/2);
	idx+=z/2;
	HOOSHYAR_Convert_UInt32ToByte(h,&buf[idx],z/2);
	
	return true;
}
//1389-05-20 Behzad Asadi Isfahani as BAI
bool HOOSHYAR_Convert_ByteToUInt16(uint16_t* number,uint8_t* buf, uint16_t bufSize)
{
	uint16_t z = sizeof(uint16_t);
	if(bufSize < z ) {return false;}
	
	*number = (((uint16_t)buf[1])<< (z*8/2) | buf[0]);
	return true;
}
//1389-05-20 Behzad Asadi Isfahani as BAI
bool HOOSHYAR_Convert_ByteToUInt32(uint32_t* number,uint8_t* buf, uint16_t bufSize)
{
	uint16_t z = sizeof(uint32_t);
	if(bufSize < z ) {return false;}
	uint16_t l = 0;
	uint16_t h = 0;
	uint16_t idx = 0;
	
	HOOSHYAR_Convert_ByteToUInt16(&l,&buf[idx],z/2);
	idx+=z/2;
	HOOSHYAR_Convert_ByteToUInt16(&h,&buf[idx],z/2);
	
	*number = (((uint32_t)h)<< (z*8/2) | l);
	return true;
}
//1389-05-20 Behzad Asadi Isfahani as BAI
bool HOOSHYAR_Convert_ByteToUInt64(uint64_t* number,uint8_t* buf, uint16_t bufSize)
{
	uint16_t z = sizeof(uint64_t);
	if(bufSize < z ) {return false;}
	
	uint32_t l = 0;
	uint32_t h = 0;
	uint16_t idx = 0;
	
	HOOSHYAR_Convert_ByteToUInt32(&l,&buf[idx],z/2);
	idx+=z/2;
	HOOSHYAR_Convert_ByteToUInt32(&h,&buf[idx],z/2);
	
	*number = (((uint64_t)h)<< (z*8/2) | l);
	return true;
}
//1389-05-20 Behzad Asadi Isfahani as BAI
bool HOOSHYAR_Convert_Test()
{
	uint64_t number = 0xFEDCBA9876543210;
	uint8_t dec[32]={0};
	
	HOOSHYAR_Convert_UInt64ToByte(number,dec,sizeof(uint64_t));
	Monitor_ShowNewline();
	Monitor_ShowDecimal(number);
	Monitor_ShowChar(',');
	
	return true;
	
}



//



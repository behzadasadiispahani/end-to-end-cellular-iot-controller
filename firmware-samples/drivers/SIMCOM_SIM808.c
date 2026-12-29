
#include "SIMCOM_SIM808.h"

// ** ALL OTHER FUNCTIONS ARE REMOVED  **
////////////////////////////////////////
const uint16_t RECEIVE_DELAY = 1000;
const uint16_t TRANSMIT_DELAY = 100;

static uint8_t scanPortBuf[SCAN_RX_GSM_SIZE]={0};
//static uint8_t transmitBuf[SCAN_RX_GSM_SIZE]={0};
////////////////////////////////

//1399-04-30 Behzad Asadi Isfahani as BAI
static bool SIMCOM_SIM808LockValue=false;
bool SIMCOM_SIM808_PortLock(bool* value)
{
	bool init = *value;
	*value=true;
	return init;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void SIMCOM_SIM808_Transmit(uint8_t* buf,uint16_t bsize,uint16_t delay,bool clean)
{
	//////////////////////////////
	while(SIMCOM_SIM808_PortLock(&SIMCOM_SIM808LockValue)==true){			osDelay(50);		}
	//////////////////////////////
	if(clean)
	{
		char * cmd = "AT\r";
		HAL_UART_Transmit(&huart4,(uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY);
		osDelay(RECEIVE_DELAY);
	}
	//-----------------------------------------------------//
	HAL_UART_Transmit(&huart4, buf, bsize,delay);	
	//-----------------------------------------------------//
	//////////////////////////////
	SIMCOM_SIM808LockValue=false;
	//////////////////////////////
	return;
}
//1399-06-10 Behzad Asadi Isfahani as BAI
char * SIMCOM_SIM808_TransmitReceive
	(uint8_t* txBuf,uint16_t txSize,uint16_t transmitDelay,uint16_t receiveDelay,char* startPhr,char* endPhr,uint8_t* retBuf,uint16_t retBufSize,bool clean)
{
	//////////////////////////////
	//while(SIMCOM_SIM808_PortLock(&SIMCOM_SIM808LockValue)==true){			osDelay(50);		}
	//////////////////////////////
	//-----------------------------------------------------//
	if(clean)
	{
		char * cmd = "AT\r";
		//HAL_UART_Transmit(&huart1,(uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY);
		SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY,false);
		osDelay(RECEIVE_DELAY);
	}
	//-----------------------------------------------------//
	uint16_t before = idxWriteScanRxGsm ;
	uint16_t after 	= 0;
	uint16_t count 	= 0;
	uint16_t idx = 0 ; 
	bool found = false;
	
	if(before >= SCAN_RX_GSM_END)	{ before = SCAN_RX_GSM_START; }
	
	//char * gsm_response = (char *)(&scanRxGsm[before]);
	//-----------------------------------------------------//
	SIMCOM_SIM808_Transmit(txBuf,txSize,transmitDelay,false);
	//-----------------------------------------------------//
	uint32_t tmr=HAL_GetTick();
	while(HAL_GetTick() - tmr < receiveDelay)
	{
		osDelay(1);
		/*----------------------------------AllModes-----------------------------------*/
		if(startPhr != NULL || endPhr != NULL)
		{
			after = idxWriteScanRxGsm;
			if(after  >= SCAN_RX_GSM_END)	{ after  = SCAN_RX_GSM_START; }
			if(before == after ) {	continue;/*do not anything, just wait*/	}	
			count = after - before;
			if(before > after) 								{		count = (SCAN_RX_GSM_END   - before) + (after  - SCAN_RX_GSM_START); }			
			
			if(HooshYar_Setting.SHOW.SHOW_GSM_TRANSMIT_DEBUG && false)
			{
				uint8_t tmpp[96]={0};
				Monitor_ShowNewline();
				Monitor_ShowDateTime();
				sprintf((char*)tmpp,"\n\tWB : %u\tA : %u\tC : %u\n",before,after,count);
				Monitor_ShowString((uint8_t*)tmpp);
			}
			if(count > SCAN_RX_GSM_END)				{		count = SCAN_RX_GSM_END;		}
			
			memset(retBuf,0,retBufSize);
			uint16_t befIdx = before;
			for(idx = 0 ; idx < count && idx < retBufSize ; idx ++	,	befIdx ++)
			{
				if(befIdx >= SCAN_RX_GSM_END){	befIdx = SCAN_RX_GSM_START;}
				retBuf[idx] =scanRxGsm[befIdx];
				if(retBuf[idx] == NULL)		{	retBuf[idx] = '\r';	}
			}
		}
		/*----------------------------------AllModes-----------------------------------*/
		
		/*------------------------------------Mode1------------------------------------*/
		char * startTmp = strstr((char*)retBuf,startPhr);
		char * endTmp = strstr((char*)retBuf,endPhr);
		if(startPhr != NULL && endPhr == NULL && startTmp != NULL)
		{
			//gsm_response = startTmp;
			found = true; 
			break;
		}
		/*------------------------------------Mode1------------------------------------*/
		
		/*------------------------------------Mode2------------------------------------*/
		else if(startPhr == NULL && endPhr != NULL && endTmp != NULL)
		{
			//gsm_response = endTmp + strlen (endPhr);
			found = true; 
			break;
		}
		/*------------------------------------Mode2------------------------------------*/
		
		/*------------------------------------Mode3------------------------------------*/
		else if(startPhr != NULL && endPhr != NULL && startTmp != NULL && endTmp != NULL && endTmp > startTmp)
		{
			//gsm_response = startTmp;
			found = true; 
			break;
		}
		/*------------------------------------Mode3------------------------------------*/
	}
	if(!found)
	{
		after = idxWriteScanRxGsm;
		if(after  >= SCAN_RX_GSM_END)	{ after  = SCAN_RX_GSM_START; }
		if(before != after)
		{
			count = after - before;
			if(before > after) 								{	count = (SCAN_RX_GSM_END   - before) + (after  - SCAN_RX_GSM_START); }
			if(count > SCAN_RX_GSM_END)				{		count = SCAN_RX_GSM_END;		}
			
			memset(retBuf,0,retBufSize);
			uint16_t befIdx = before;
			for(idx = 0 ; idx < count && idx < retBufSize ; idx ++	,	befIdx ++)
			{
				if(befIdx >= SCAN_RX_GSM_END){	befIdx = SCAN_RX_GSM_START;}
				retBuf[idx] =scanRxGsm[befIdx];
				if(retBuf[idx] == NULL)		{	retBuf[idx] = '\r';	}
			}
		}
	}
	if(HooshYar_Setting.SHOW.SHOW_GSM_TRANSMIT_DEBUG)
	{
		uint8_t tmpp[96]={0};
		Monitor_ShowNewline();
		Monitor_ShowDateTime();
		sprintf((char*)tmpp,"\n--RAW DATA START\t\tWB : %u\tA : %u\tC : %u\n",before,after,count);
		Monitor_ShowString((uint8_t*)tmpp);
		Monitor_ShowString((uint8_t*)retBuf);
		//Monitor_ShowHex((uint8_t*)retBuf,idx);
		Monitor_ShowString((uint8_t*)"\n--RAW DATA END\n");
	}
	//////////////////////////////
	//SIMCOM_SIM808LockValue=false;
	//////////////////////////////
	return NULL;
}

//1399-04-30 Behzad Asadi Isfahani as BAI
void SIMCOM_SIM808_ScanPort(void)
{
	//Code removed...
}
//////////////////////////////AT Commands//////////////////////////////

//1399-04-30 Behzad Asadi Isfahani as BAI
void SIMCOM_SIM808_HardwareSleep(void)
{
	if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
	{
		uint8_t tmpp[32]={0};
		getDateTimeToString(NULL,NULL,tmpp);
		Monitor_ShowString((uint8_t*)tmpp);
		Monitor_ShowString((uint8_t*)"\tGSM SLEEP\n");
	}
	//char * cmd = "AT+CSCLK=1\r";
	//SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY,true);
	//osDelay(RECEIVE_DELAY);
	//cmd = "AT&W\r";
	//SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY,true);
	
	HAL_GPIO_WritePin(GSM_DTR_GPIO_Port,GSM_DTR_Pin,GPIO_PIN_SET);
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void SIMCOM_SIM808_HardwareWakeup(void)
{
	if(HooshYar_Setting.SHOW.SHOW_GSM_DEBUG && false)
	{
		uint8_t tmpp[32]={0};
		getDateTimeToString(NULL,NULL,tmpp);
		Monitor_ShowString((uint8_t*)tmpp);
		Monitor_ShowString((uint8_t*)"\tGSM Wakeup\n");
	}
	HAL_GPIO_WritePin(GSM_DTR_GPIO_Port,GSM_DTR_Pin,GPIO_PIN_RESET);
	
	//char * cmd = "AT+CSCLK=0\r";
	//SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY,true);
	//osDelay(RECEIVE_DELAY);
	//cmd = "AT&W\r";
	//SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY,true);
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void SIMCOM_SIM808_HardwareReset(void)
{
	
	if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
	{
		uint8_t tmpp[32]={0};
		getDateTimeToString(NULL,NULL,tmpp);
		Monitor_ShowString((uint8_t*)tmpp);
		Monitor_ShowString((uint8_t*)"\tGSM RESET...\n");
	}
	HAL_GPIO_WritePin(GSM_RESET_GPIO_Port,GSM_RESET_Pin,GPIO_PIN_SET);//pullup
	osDelay(1000);
	HAL_GPIO_WritePin(GSM_RESET_GPIO_Port,GSM_RESET_Pin,GPIO_PIN_RESET);//pulldown
	osDelay(5000);
	//SIM808_CONFIG.IS_RI_SIGNAL = false;//TODO:
	
	/*
	//Hardware turnoff
	HAL_GPIO_WritePin(GPIOG,GSM_PWRKEY_Pin,GPIO_PIN_SET);//pullup
	osDelay(1000);
	HAL_GPIO_WritePin(GPIOG,GSM_PWRKEY_Pin,GPIO_PIN_RESET);//pulldown
	osDelay(1000);
	HAL_GPIO_WritePin(GPIOG,GSM_PWRKEY_Pin,GPIO_PIN_SET);//pullup
	
	*/
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void SIMCOM_SIM808_HardwarePowerOn(void)
{
	if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
	{
		uint8_t tmpp[32]={0};
		getDateTimeToString(NULL,NULL,tmpp);
		Monitor_ShowString((uint8_t*)tmpp);
		Monitor_ShowString((uint8_t*)"\tGSM TurnOn...\n");
	}
	//Hardware turn on
	
	HAL_GPIO_WritePin(GSM_PWRKEY_GPIO_Port,GSM_PWRKEY_Pin,GPIO_PIN_SET);//pullup
	osDelay(1000);
	HAL_GPIO_WritePin(GSM_PWRKEY_GPIO_Port,GSM_PWRKEY_Pin,GPIO_PIN_RESET);//pulldown
	
	return ;
}
//1399-06-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_AT(void)
{
	//SIMCOM_SIM808_Clean();
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * 	cmd = "AT\r";
	memset((uint8_t*)gsm_respBuf,0,bufSize);
	char * 	gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	char * ate = strstr((char*)gsm_respBuf,cmd);
	char * okey2 = strstr((char*)gsm_respBuf,GSM_OKEY);
	if(ate != NULL && okey2 != NULL && okey2 > ate)
	{		
		cmd = "ATE&W\r";
		memset((uint8_t*)gsm_respBuf,0,bufSize);
		gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
		ate = strstr((char*)gsm_respBuf,cmd);
		okey2 = strstr((char*)gsm_respBuf,GSM_OKEY);
		if(ate != NULL && okey2 != NULL && okey2 > ate)
		{		
			if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
			{
				uint8_t tmpp[32]={0};
				getDateTimeToString(NULL,NULL,tmpp);
				Monitor_ShowString((uint8_t*)tmpp);
				Monitor_ShowString((uint8_t*)"\tGSM Line was Detected\n");
			}
			return true;
		}
	}
	return false;
}
//1399-06-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_ID_Info(void)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "ATI\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,cmd);
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if( at != NULL && okey != NULL && okey > at)
	{
		at += strlen(cmd)+2;
		memcpy((uint8_t*)SIM808_CONFIG.ID_INFO,at,((okey - 2) - at > GSM_ID_BUF_SIZE) ? GSM_ID_BUF_SIZE : (okey - 2) - at > 0 ? (okey - 2) - at : 0);		
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			memset(gsm_respBuf,0,bufSize);
			getDateTimeToString(NULL,NULL,gsm_respBuf);
			Monitor_ShowString((uint8_t*)gsm_respBuf);
			memset(gsm_respBuf,0,bufSize);
			sprintf((char*)gsm_respBuf,"\tID Info (%s)\n",SIM808_CONFIG.ID_INFO);
			Monitor_ShowString((uint8_t*)gsm_respBuf);
		}
		return true;
	}
	return false;
}
//1399-06-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_ID_Software(void)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+GMR\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,"Revision:");
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if( at != NULL && okey != NULL && okey > at)
	{
		at += strlen("Revision:");
		memcpy((uint8_t*)SIM808_CONFIG.ID_SOFTWARE,at,((okey - 2) - at > GSM_ID_BUF_SIZE) ? GSM_ID_BUF_SIZE : (okey - 2) - at > 0 ? (okey - 2) - at : 0) ;
		
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			memset(gsm_respBuf,0,bufSize);
			getDateTimeToString(NULL,NULL,gsm_respBuf);
			Monitor_ShowString((uint8_t*)gsm_respBuf);
			memset(gsm_respBuf,0,bufSize);
			sprintf((char*)gsm_respBuf,"\tID Software (%s)\n",SIM808_CONFIG.ID_SOFTWARE);
			Monitor_ShowString((uint8_t*)gsm_respBuf);
		}
		return true;
	}
	return false;
}
//1399-06-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_IMEI(void)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+GSN\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,cmd);
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if( at != NULL && okey != NULL && okey > at)
	{
		at += strlen(cmd)+2;
		memcpy((uint8_t*)SIM808_CONFIG.IMEI,at,((okey - 2) - at > GSM_ID_BUF_SIZE) ? GSM_ID_BUF_SIZE : (okey - 2) - at > 0 ? (okey - 2) - at : 0) ;
		
		////////////////////////////////////////////////
		//TODO: To Create HooshYar_Setting.DEVICE_SERIAL
		sprintf((char*)HooshYar_Setting.DEVICE_SERIAL,"HOYH%s%s",&SIM808_CONFIG.IMEI[GSM_ID_BUF_SIZE/3],SIM808_CONFIG.IMEI);
		////////////////////////////////////////////////
		
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			memset(gsm_respBuf,0,bufSize);
			getDateTimeToString(NULL,NULL,gsm_respBuf);
			Monitor_ShowString((uint8_t*)gsm_respBuf);
			memset(gsm_respBuf,0,bufSize);
			sprintf((char*)gsm_respBuf,"\tID IMEI (%s)\n",SIM808_CONFIG.IMEI);
			Monitor_ShowString((uint8_t*)gsm_respBuf);
		}
		return true;
	}
	return false;
}
//1399-06-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_ActivityStatus(void)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+CPAS\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,"+CPAS: ");
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if( at != NULL && okey != NULL && okey > at)
	{
		at += strlen("+CPAS: ");
		char status = *at;
		SIM808_CONFIG.ACTIVITY_STAT = status;
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			uint8_t tmpp[16]={0};
			Monitor_ShowNewline();
			Monitor_ShowDateTime();
			Monitor_ShowString((uint8_t*)"\tActivity Status ");
			if(status == '0'){  Monitor_ShowString((uint8_t*)"Ready");}
			else if(status == '2'){  Monitor_ShowString((uint8_t*)"Unknown");}
			else if(status == '3'){  Monitor_ShowString((uint8_t*)"Ringing");}
			else if(status == '4'){  Monitor_ShowString((uint8_t*)"Call in progress");}
			
			memset(tmpp,0,16);
			sprintf((char*)tmpp,"(%c)\n",status);
			Monitor_ShowString((uint8_t*)tmpp);
				
		}
		return true;
	}
	return false;
}
//1399-06-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_SignalQuality(void)
{
	/*
	RSSI  			 dBm			Condition
	
		2					-109			Marginal
		3					-107			Marginal
		4					-105			Marginal
		5					-103			Marginal
		6					-101			Marginal
		7					-99				Marginal
		8					-97				Marginal
		9					-95				Marginal
		10				-93				OK
		11				-91				OK
		12				-89				OK
		13				-87				OK
		14				-85				OK
		15				-83				Good
		16				-81				Good
		17				-79				Good
		18				-77				Good
		19				-75				Good
		20				-73				Excellent
		21				-71				Excellent
		22				-69				Excellent
		23				-67				Excellent
		24				-65				Excellent
		25				-63				Excellent
		26				-61				Excellent
		27				-59				Excellent
		28				-57				Excellent
		29				-55				Excellent
		30				-53				Excellent
	*/
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+CSQ\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,"+CSQ: ");
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if( at != NULL && okey != NULL && okey > at)
	{
		at += strlen("+CSQ: ");
		char tmp[4]={0};
		tmp [0] = *at;
		at++;
		tmp[1] = *at;
		uint8_t sq = (uint8_t)atoi(tmp);
		SIM808_CONFIG.SIGNAL_QUALITY = sq;
		
		
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			uint8_t tmpp[64]={0};
			getDateTimeToString(NULL,NULL,tmpp);
			Monitor_ShowString((uint8_t*)tmpp);
			memset(tmpp,0,64);
			sprintf((char*)tmpp,"\tSignal Quality (%u,",sq);
			Monitor_ShowString((uint8_t*)tmpp);	

			if(sq<2)											{		Monitor_ShowString((uint8_t*)"LOST Signal)\n");	}
			else if(sq>=2  && sq <=9) 		{		Monitor_ShowString((uint8_t*)"Marginal Signal)\n");	}
			else if(sq>=10 && sq <=14)		{		Monitor_ShowString((uint8_t*)"Ok Signal)\n"); 				}
			else if(sq>=15 && sq <=19)		{		Monitor_ShowString((uint8_t*)"Good Signal)\n"); 			}
			else if(sq>=20 && sq <=30)		{		Monitor_ShowString((uint8_t*)"Excellent Signal)\n"); }
			else if(sq == 99)							{		Monitor_ShowString((uint8_t*)"Not Known/Not Detectable Signal)\n"); }
		}
		return true;
	}
	return false;
}

//1399-06-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_OperatorName(void)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+CSPN?\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY,RECEIVE_DELAY,"+CSPN: ",GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,"+CSPN: ");
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if( at != NULL && okey != NULL && okey > at)
	{
		at += strlen("+CSPN: ") + 1;
		memcpy((uint8_t*)SIM808_CONFIG.OP_NAME,at,((okey - 5) - at > GSM_ID_BUF_SIZE) ? GSM_ID_BUF_SIZE : (okey - 5) - at > 0 ? (okey - 5) - at : 0);
		
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			memset(gsm_respBuf,0,bufSize);
			getDateTimeToString(NULL,NULL,gsm_respBuf);
			Monitor_ShowString((uint8_t*)gsm_respBuf);
			memset(gsm_respBuf,0,bufSize);
			sprintf((char*)gsm_respBuf,"\tOperator name (%s)\n",SIM808_CONFIG.OP_NAME);
			Monitor_ShowString((uint8_t*)gsm_respBuf);
		}
		return true;
	}
	return false;
}
//1399-06-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_QueryTemperature(void)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+CMTE?\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,"+CMTE: ");
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if( at != NULL && okey != NULL && okey > at)
	{
		at += strlen("+CMTE: ")+2;
		char tmp[5]={0};
		tmp[0] = *at; at++;
		tmp[1] = *at; at++;
		tmp[2] = *at; at++;
		tmp[3] = *at; at++;
		tmp[4] = *at; at++;
		uint16_t temperature= (uint16_t)(atof(tmp)*100);
		SIM808_CONFIG.TEMPERAURE = temperature;
		
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			uint8_t tmpp[64]={0};
			getDateTimeToString(NULL,NULL,tmpp);
			Monitor_ShowString((uint8_t*)tmpp);
			memset(tmpp,0,64);
			sprintf((char*)tmpp,"\tTemperature (%u)\n",temperature);
			Monitor_ShowString((uint8_t*)tmpp);
				
		}
		return true;
	}
	return false;
}
//1399-06-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_NetRegisterStatus(void)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+CGREG?\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,"+CGREG: ");
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if(!(at != NULL && okey != NULL && okey > at))
	{		return false;		}
	
	//+CGREG: 2,1,"A690","4388"		
	char * n;
	char * stat;
	char * lac;
	char * ci;
	n = at + strlen((char *)"+CGREG: ");
	if(n == NULL) 						{return false;}
	stat = n + 2;
	if(stat == NULL) {return false;}

	if(	SIM808_CONFIG.NET_REG_STAT.n != *n || SIM808_CONFIG.NET_REG_STAT.stat != *stat)
	{
		
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			uint8_t tmpp[32]={0};
			getDateTimeToString(NULL,NULL,tmpp);
			Monitor_ShowString((uint8_t*)tmpp);
			switch(*n)
			{
				case '0':	{Monitor_ShowString((uint8_t*)"\tDisable Net Reg URC\n"); break;}
				case '1':	{Monitor_ShowString((uint8_t*)"\tEnable Net Reg URC\n"); break;}
				case '2':	{Monitor_ShowString((uint8_t*)"\tEnable Net Reg & Loc Info URC"); break;}
			}
			switch(*stat)
			{
				case '0':	{Monitor_ShowString((uint8_t*)"\tNot Registered, Not Searching\n"); break;}
				case '1':	{Monitor_ShowString((uint8_t*)"\tHome Net Registered"); break;}
				case '2':	{Monitor_ShowString((uint8_t*)"\tNot registered, Searching\n"); break;}
				case '3':	{Monitor_ShowString((uint8_t*)"\tRegistration denied\n"); break;}
				case '4':	{Monitor_ShowString((uint8_t*)"\tUnknown Net\n"); break;}
				case '5':	{Monitor_ShowString((uint8_t*)"\tRoaming Registered"); break;}
			}
		}
		SIM808_CONFIG.NET_REG_STAT.n = *n;
		SIM808_CONFIG.NET_REG_STAT.stat = *stat;
		////////////////////////////////////////
		static uint8_t tryCount=0;
		if(tryCount >	30)
		{
			tryCount = 0;

			if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
			{
				uint8_t tmpp[32]={0};
				getDateTimeToString(NULL,NULL,tmpp);
				Monitor_ShowString((uint8_t*)tmpp);
				Monitor_ShowString((uint8_t*)"\tGSM Registering Problem, GSM will reset to fix\n");
			}
			SIMCOM_SIM808_HardwareReset();
		}
		if(*n == '0' || *n == '1')
		{
			char * cmd = "\rAT+CGREG=2\r";	
			SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY,true);
			osDelay(TRANSMIT_DELAY);
			tryCount ++;
		}
		if(*stat == '0' || *stat == '3' || *stat == '4')
		{
			SIMCOM_SIM808_Functionality();
			tryCount++;
			return false;		
		}
		tryCount = 0;
		////////////////////////////////////////
		if(*n == '2' && *stat == '1')
		{
			if(stat+14 == NULL){return false;}
			char tmp[24]={0};
			lac = stat + 3;		ci = lac + 7;
			memcpy(tmp,lac,4);
			uint16_t lacL = (uint16_t)strtoul(tmp,NULL,16);
			memset(tmp,0,24);
			memcpy(tmp ,ci,4);
			uint16_t ciL = (uint16_t)strtoul(tmp,NULL,16);
			//////////////////////////////////////
			if(SIM808_CONFIG.NET_REG_STAT.lac != lacL || SIM808_CONFIG.NET_REG_STAT.ci != ciL)
			{
				SIM808_CONFIG.NET_REG_STAT.lac = lacL;
				SIM808_CONFIG.NET_REG_STAT.ci = ciL;
			}				
			if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
			{
				memset(tmp,0,24);
				sprintf(tmp,"\tNET LAC\t(%04X",SIM808_CONFIG.NET_REG_STAT.lac);
				Monitor_ShowString((uint8_t*)tmp);
				memset(tmp,0,24);
				sprintf(tmp,")\tNET CI\t(%04X",SIM808_CONFIG.NET_REG_STAT.ci);
				Monitor_ShowString((uint8_t*)tmp);
				Monitor_ShowChar(')');
				Monitor_ShowNewline();
			}
			return true;
		}
		//TODO: Save
	}
	if(*n == '2' && *stat == '1')	{		return true;		}		
		
	return false;
}
//1399-06-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_Functionality(void)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+CFUN?\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,"+CFUN: ");
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if(at != NULL && okey != NULL && okey > at)
	{ 
		char stat = *(at + strlen("+CFUN: "));
		if(stat == NULL) {return false;}
		
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			uint8_t tmpp[32]={0};
			getDateTimeToString(NULL,NULL,tmpp);
			Monitor_ShowString((uint8_t*)tmpp);
			
			if(SIM808_CONFIG.CFUN_STAT != stat)
			{
				switch(stat)
				{
					case '0':					Monitor_ShowString((uint8_t*)"\tMinimum functionality");					break;
					case '1':					Monitor_ShowString((uint8_t*)"\tFull functionality");					break;
					case '4':					Monitor_ShowString((uint8_t*)"\tDisable phone both transmit and receive RF circuits");					break;
				}
				memset(tmpp,0,32);
				sprintf((char*)tmpp,"(%c)\n",stat);
				Monitor_ShowString((uint8_t*)tmpp);
			}
		}
		//TODO: Save
		SIM808_CONFIG.CFUN_STAT = stat;
		if(stat=='1'){	return true;}
	}
	char * cmdSet = "AT+CFUN=1\r";
	SIMCOM_SIM808_Transmit((uint8_t*)cmdSet,strlen(cmdSet),TRANSMIT_DELAY,true);
	return false;
}
//1399-06-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_BatteryStatus(void)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+CBC\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,"+CBC: ");
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if(at != NULL && okey != NULL && okey > at)
	{
		char tmp[8]={0};
		char i=0;
		char* first = at + strlen((const char *)"+CBC: ");
		
		//Monitor_ShowChar(*first);
		if(first == NULL) {return false;}
		uint8_t bcs = *first;
		//////////////////////	
		first+=2;
		//Monitor_ShowChar(*first);
		bool bclFound = false;
		while(*first != 0) 
		{
			if(*first == ',') {bclFound = true; break;}
			tmp[i++]=*first;
			first++;
		}
		if(!bclFound) {return false;}
		uint8_t bcl = (uint8_t)atoi(tmp);
		//////////////////////
		memset(tmp,0,8);
		first++;
		i=0;
		//Monitor_ShowChar(*first);
		bool voltageFound = false;
		while(*first != 0) 
		{
			if(*first == '\r'){voltageFound = true; break;}
			tmp[i++]=*first;
			first++;
		}
		if(!voltageFound) {return false;}
		uint16_t voltage =(uint16_t)atoi(tmp);
		//////////////////////
		if(SIM808_CONFIG.BATT_STAT.bcs != bcs || SIM808_CONFIG.BATT_STAT.bcl != bcl || SIM808_CONFIG.BATT_STAT.voltage != voltage)
		{
			SIM808_CONFIG.BATT_STAT.bcl = bcl;
			SIM808_CONFIG.BATT_STAT.bcs = bcs;
			SIM808_CONFIG.BATT_STAT.voltage = voltage;
			//TODO: Save
		
			if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
			{
				uint8_t tmpp[64]={0};
				getDateTimeToString(NULL,NULL,tmpp);
				Monitor_ShowString((uint8_t*)tmpp);
				
				switch(bcs)
				{
					case '0':
					Monitor_ShowString((uint8_t*)"\tME is not charging");
					break;
					case '1':
					Monitor_ShowString((uint8_t*)"\tME is charging");
					break;
					case '2':
					Monitor_ShowString((uint8_t*)"\tCharging has finished");
					break;
				}
				memset(tmpp,0,64);
				sprintf((char*)tmpp,"(%c)\tBattery connection level",bcs);
				Monitor_ShowString((uint8_t*)tmpp);
				
				memset(tmpp,0,64);
				sprintf((char*)tmpp,"(%u%%)\tBattery voltage(mV)",bcl);
				Monitor_ShowString((uint8_t*)tmpp);
				//////////////////////
				memset(tmpp,0,64);
				sprintf((char*)tmpp,"(%u)\n",voltage);
				Monitor_ShowString((uint8_t*)tmpp);
			}
		}
		return true;
	}
	return false;
}

//1399-05-20 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_Http_InputData(bool inited)
{
	//Response DOWNLOAD
	/*
			<size> Size in bytes of the data to POST.	1-319488 (bytes)	,0 means delete all the content.
			<time> 1000-120000 (millisecond) Maximum time in milliseconds to input data.
	*/
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
//	char * gsm_resp ;
	if(!inited)
	{
		char cmd [32]={0};
		sprintf(cmd,"AT+HTTPDATA=%u,%u\r",InternetPacket.TxLen,InternetPacket.TxDelay);
		//gsm_resp = 
		SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
		//SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY);
	}
	else if(inited)
	{
		
		//gsm_resp = 
		SIMCOM_SIM808_TransmitReceive((uint8_t*)InternetPacket.Tx,InternetPacket.TxLen,TRANSMIT_DELAY,RECEIVE_DELAY,NULL,NULL,gsm_respBuf,bufSize,false);
		//SIMCOM_SIM808_Transmit((uint8_t*)InternetPacket.Tx,InternetPacket.TxLen,TRANSMIT_DELAY,false);
		//osDelay(2000);
	}
	return true;
}
//1399-05-20 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_Http_MethodPost(void)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+HTTPACTION=1\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,cmd);
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if(!(at != NULL && okey != NULL && okey > at))
	{
		return false;
	}
	return true;
}

//1399-05-20 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_Http_MethodGet(void)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+HTTPACTION=0\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,cmd);
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if(!(at != NULL && okey != NULL && okey > at))		{		return false;			}
	
	return true;
}

//1399-05-20 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_Http_ReadResponse(void)
{
	//Read data when AT+HTTPACTION=0 or AT+HTTPDATA is executed
	/*
	Response 

	+HTTPREAD: <date_len>
	<data>
	OK
	
	*/
	char cmd[32] = {0};
	//idxWriteScanRxGsm = idxReadScanRxGsm = SCAN_RX_GSM_START;
	//sprintf(cmd,"AT+HTTPREAD\r");
	sprintf(cmd,"AT+HTTPREAD=%llu,%llu\r",SIM808_CONFIG.HTTP_ACT_DATA_START,SIM808_CONFIG.HTTP_ACT_DATA_LEN);
	SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY,true);
	return false;
}
//1399-05-20 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_Http_ReadStatus(void)
{
	char * cmd = "AT+HTTPSTATUS?\r";
	//+HTTPSTATUS: <mode>,<status>,<finish>,<remain>			OK
	SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY,true);
	return false;
}
/////////////////////////////////////////////// BEARER

//1399-04-30 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_Close_Bearer_IP_Base_Settings(void)
{	
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "\rAT+SAPBR=0,1\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,cmd);
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if(at != NULL && okey != NULL && okey > at)
	{
		if(HooshYar_Setting.SHOW.SHOW_GSM_DEBUG)
		{
			uint8_t tmpp[32]={0};
			getDateTimeToString(NULL,NULL,tmpp);
			Monitor_ShowString((uint8_t*)tmpp);
			Monitor_ShowString((uint8_t*)"\tClosing Bearer\n");
		}
		return true;
	}
	
	return false;
}

//1399-06-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_Open_Bearer_IP_Base_Settings(void)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+SAPBR=1,1\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,cmd);
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if(at != NULL && okey != NULL && okey > at)
	{
		if(HooshYar_Setting.SHOW.SHOW_GSM_DEBUG)
		{
			uint8_t tmpp[32]={0};
			getDateTimeToString(NULL,NULL,tmpp);
			Monitor_ShowString((uint8_t*)tmpp);
			Monitor_ShowString((uint8_t*)"\tOpening Bearer\n");
		}
		return true;
	}
	return false;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_Get_Bearer_IP_Base_Settings(void)
{
	/*
	+SAPBR:
	CONTYPE: GPRS
	APN: CMNET
	PHONENUM: 
	USER: 
	PWD: 
	RATE: 2
	*/
	const uint16_t bufSize = 128;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+SAPBR=4,1\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,3000,"+SAPBR:\r",GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,"+SAPBR:\r");
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if(!(at != NULL && okey != NULL && okey > at))
	{			return false;			}
	
	bool firstCondition=false, secondCondition = false;
	char * sapbr		= at																		+ strlen("+SAPBR:");
	if(sapbr == NULL)											{	return false;		}
	char * contype	= strstr(sapbr,"CONTYPE: ") 						+ strlen("CONTYPE: ");
	if(contype == NULL)										{	return false;		}
	char * apn			= strstr(sapbr,"APN: ") 								+ strlen("APN: ");
	if(apn == NULL)												{	return false;		}
	char * phonenum = strstr(sapbr,"PHONENUM: ") 						+ strlen("PHONENUM: ");
	if(phonenum == NULL)									{	return false;		}
	char * user			= strstr(sapbr,"USER: ") 								+ strlen("USER: ");
	if(user == NULL)											{	return false;		}
	char * pwd			= strstr(sapbr,"PWD: ") 								+ strlen("PWD: ");
	if(pwd == NULL)												{	return false;		}
	char * rate			= strstr(sapbr,"RATE: ") 								+ strlen("RATE: ");
	if(rate == NULL)											{	return false;		}
	uint8_t tmp[GSM_BEARER_PARAM_BUF_SIZE] = {0};
	uint8_t idx = 0;
	//////////////////////////////////////////////////////
	memset((void*)SIM808_CONFIG.BEARER_SETTING.contype,0,GSM_BEARER_PARAM_BUF_SIZE);
	bool found=false;
	while(*contype != 0 && idx < GSM_BEARER_PARAM_BUF_SIZE)
	{
		if(*contype == '\r'){	found = true; 			break;	}
		tmp[idx] = *contype;
		idx++;
		contype++;
	}
	if(!found){		return false; }
	found = false;
	memcpy((void*)SIM808_CONFIG.BEARER_SETTING.contype,tmp,idx);
	//////////////////////////////////////////////////////
	memset((void*)SIM808_CONFIG.BEARER_SETTING.apn,0,GSM_BEARER_PARAM_BUF_SIZE);
	idx = 0;
	while(*apn != 0 && idx < GSM_BEARER_PARAM_BUF_SIZE)
	{
		if(*apn == '\r'){	found = true; 			break;	}
		tmp[idx] = *apn;
		idx++;
		apn++;
	}
	if(!found){		return false; }
	found = false;
	memcpy((void*)SIM808_CONFIG.BEARER_SETTING.apn,tmp,idx);
	//////////////////////////////////////////////////////
	memset((void*)SIM808_CONFIG.BEARER_SETTING.phonenum,0,GSM_BEARER_PARAM_BUF_SIZE);
	idx = 0;
	while(*phonenum != 0 && idx < GSM_BEARER_PARAM_BUF_SIZE)
	{
		if(*phonenum == '\r'){	found = true; 			break;	}
		tmp[idx] = *phonenum;
		idx++;
		phonenum++;
	}
	if(!found){		return false; }
	found = false;
	memcpy((void*)SIM808_CONFIG.BEARER_SETTING.phonenum,tmp,idx);
	//////////////////////////////////////////////////////
	memset((void*)SIM808_CONFIG.BEARER_SETTING.user,0,GSM_BEARER_PARAM_BUF_SIZE);
	idx = 0;
	while(*user != 0 && idx < GSM_BEARER_PARAM_BUF_SIZE)
	{
		if(*user == '\r'){	found = true; 			break;	}
		tmp[idx] = *user;
		idx++;
		user++;
	}
	if(!found){		return false; }
	found = false;
	memcpy((void*)SIM808_CONFIG.BEARER_SETTING.user,tmp,idx);
	//////////////////////////////////////////////////////
	memset((void*)SIM808_CONFIG.BEARER_SETTING.pwd,0,GSM_BEARER_PARAM_BUF_SIZE);
	idx = 0;
	while(*pwd != 0 && idx < GSM_BEARER_PARAM_BUF_SIZE)
	{
		if(*pwd == '\r'){	found = true; 			break;	}
		tmp[idx] = *pwd;
		idx++;
		pwd++;
	}
	if(!found){		return false; }
	found = false;
	memcpy((void*)SIM808_CONFIG.BEARER_SETTING.pwd,tmp,idx);
	//////////////////////////////////////////////////////
	SIM808_CONFIG.BEARER_SETTING.rate = *rate;	
	if(*rate != '3' && false)
	{
		cmd = "AT+SAPBR=3,1,\"RATE\",\"3\"\r";
		SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,true);
		return false;
	}
	//////////////////////////////////////////////////////
	if(strstr((char*)SIM808_CONFIG.BEARER_SETTING.contype, "GPRS")==NULL)
	{
		if(HooshYar_Setting.SHOW.SHOW_GSM_DEBUG)
		{
			uint8_t tmpp[32]={0};
			getDateTimeToString(NULL,NULL,tmpp);
			Monitor_ShowString((uint8_t*)tmpp);
			Monitor_ShowString((uint8_t*)"\tSET Contype\n");
		}
		cmd = "AT+SAPBR=3,1,\"Contype\",\"GPRS\"\r";
		SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY,true);
		return false;
	}
	else	{		firstCondition = true;	}
	if(strstr((char*)SIM808_CONFIG.BEARER_SETTING.apn ,"CMNET")==NULL)
	{
		if(HooshYar_Setting.SHOW.SHOW_GSM_DEBUG)
		{
			uint8_t tmpp[32]={0};
			getDateTimeToString(NULL,NULL,tmpp);
			Monitor_ShowString((uint8_t*)tmpp);
			Monitor_ShowString((uint8_t*)"\tSET APN\n");
		}
		cmd = "AT+SAPBR=3,1,\"APN\",\"CMNET\"\r";
		SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen(cmd),TRANSMIT_DELAY,true);
		return false;
	}
	else	{		secondCondition = true;	}
	
	if(firstCondition && secondCondition)
	{			
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			Monitor_ShowNewline();
			Monitor_ShowDateTime();
			Monitor_ShowString((uint8_t*)"\tThe Valid Setting was Detected");
			Monitor_ShowString((uint8_t*)"\t\tcontype :");
			Monitor_ShowString((uint8_t*)SIM808_CONFIG.BEARER_SETTING.contype);
			Monitor_ShowString((uint8_t*)"\tapn :");
			Monitor_ShowString((uint8_t*)SIM808_CONFIG.BEARER_SETTING.apn);
			Monitor_ShowString((uint8_t*)"\tphone :");
			Monitor_ShowString((uint8_t*)SIM808_CONFIG.BEARER_SETTING.phonenum);
			Monitor_ShowString((uint8_t*)"\tuser :");
			Monitor_ShowString((uint8_t*)SIM808_CONFIG.BEARER_SETTING.user);
			Monitor_ShowString((uint8_t*)"\tpass :");
			Monitor_ShowString((uint8_t*)SIM808_CONFIG.BEARER_SETTING.pwd);
			Monitor_ShowString((uint8_t*)"\trate :");
			Monitor_ShowChar(SIM808_CONFIG.BEARER_SETTING.rate);
			Monitor_ShowChar('\n');
			Monitor_ShowChar('\n');
		}
		return true;
	}
	return false;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_Query_Bearer_IP_Base_Settings(void)
{	
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "\rAT+SAPBR=2,1\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,"+SAPBR: ",GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,"+SAPBR: ");
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if(!(at != NULL && okey != NULL && okey > at))
	{			return false;			}
	
	//	+SAPBR: 1,3,"0.0.0.0"
	char * cid			= at																		+ strlen("+SAPBR: ");
	if(cid==NULL)						{		return false;		}
	char * stat			= cid																		+ 2;
	if(stat==NULL)						{		return false;		}
	char * ip				= stat																	+ 3;
	if(ip==NULL)						{		return false;		}
	uint8_t tmp[16]={0};
	uint8_t idx = 0;
	bool found = false;
	while(*ip != 0 && idx < 16)
	{
		if(*ip == '\r' ) {	found = true;  break;		}
		tmp[idx] = *ip;
		idx++;
		ip++;
	}
	if(!found)	{	return false; }
	//if(idx< 6) {return false;}

	//if(	SIM808_CONFIG.BEARER_SETTING.cid != *cid || SIM808_CONFIG.BEARER_SETTING.stat != *stat ||	
	//		strstr((char*)SIM808_CONFIG.BEARER_SETTING.ip,(char*)tmp)==NULL	)
	//{
	SIM808_CONFIG.BEARER_SETTING.cid = *cid;
	SIM808_CONFIG.BEARER_SETTING.stat = *stat;
	memset((uint8_t*)SIM808_CONFIG.BEARER_SETTING.ip,0,GSM_BEARER_IP_BUF_SIZE);
	memcpy((uint8_t*)SIM808_CONFIG.BEARER_SETTING.ip,tmp,idx-1);
	//}
	if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
	{
		uint8_t tmpp[128]={0};
		Monitor_ShowNewline();
		Monitor_ShowDateTime();
		sprintf((char*)tmpp,"\tBearer cid : %c\tBearer stat : %c\tBearer ip : %s\n",
				SIM808_CONFIG.BEARER_SETTING.cid,SIM808_CONFIG.BEARER_SETTING.stat,SIM808_CONFIG.BEARER_SETTING.ip);
		Monitor_ShowString((uint8_t*)tmpp);
	}
	return true;
}

///////////////////////////////////////////////	BLUETOOTH
//1399-10-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_BTPower(bool setOn)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd;
	if(setOn)	{cmd = "AT+BTPOWER=1\r";}
	if(!setOn)	{cmd = "AT+BTPOWER=0\r";}
		
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,5000,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,cmd);
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if(at != NULL && okey != NULL && okey > at)
	{
		//TODO: Save
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			uint8_t tmpp[64]={0};
			Monitor_ShowNewline();
			Monitor_ShowDateTime();
			sprintf((char*)tmpp,"\tBluetooth set to %s\n",setOn ? "Turn On" : "Turn Off");
			Monitor_ShowString((uint8_t*)tmpp);
		}
		return true;
	}
	return false;
}
//1399-10-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_BTHost(void)
{
	//Code Removed...
	return false;
}
//1399-10-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_BTStatus(void)
{
	const uint16_t bufSize = 64;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+BTSTATUS?\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,"+BTSTATUS: ");
	char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if(at != NULL && okey != NULL && okey > at)
	{
		at+=strlen((const char *)"+BTSTATUS: ") + 1;
		
		
		//TODO: Save
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			uint8_t tmpp[64]={0};
			Monitor_ShowNewline();
			Monitor_ShowDateTime();
			sprintf((char*)tmpp,"\tBTSTATUS (%s)\n",at);
			Monitor_ShowString((uint8_t*)tmpp);
		}
		return true;
	}
	return false;
}
//1399-10-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_BTScan(void)
{
	const uint16_t bufSize = 128;
	uint8_t gsm_respBuf[bufSize]={0};
	char * cmd = "AT+BTSCAN=1,10\r";
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,12000,"+BTSCAN: 1",NULL,gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,"+BTSCAN: 1");
	//char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	if(at != NULL)// && okey != NULL && okey > at)
	{
		//osDelay(100);
		Monitor_ShowString((uint8_t*)"Scan finish");
		return true;
	}
	return false;
}


//1399-10-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_BTPairing(char * ptr)
{
	char * 											pairing 	= ptr + strlen ("+BTPAIRING: ") + 1;
	uint8_t 										idx 			= 0;
	bool 												found			=	false;
	
	while(*pairing != NULL)
	{
		if(*pairing == '\"')		{	found =	true;		pairing += 2; 	break;}
		HooshYar_Setting.Device_Bluetooth.DEVICE_NAME[idx] = *pairing;
		idx ++;
		pairing  ++;
	}
	if(!found) {return false;}
	found=false;
	idx = 0;
	while(*pairing != NULL)
	{
		if(*pairing == ',')		{	found =	true;		pairing++; 	break;}
		HooshYar_Setting.Device_Bluetooth.DEVICE_ADDRESS[idx] = *pairing;
		idx ++;
		pairing  ++;
	}
	if(!found) {return false;}
	found=false;
	idx = 0;
	while(*pairing != NULL)
	{
		if(*pairing == '\r')	{	found =	true;		pairing++; 	break;}
		HooshYar_Setting.Device_Bluetooth.DEVICE_PASSKEY[idx] = *pairing;
		idx ++;
		pairing  ++;
	}
	if(!found) {return false;}
	found=false;
	idx = 0;
	
	if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
	{
		//osDelay(100);
		Monitor_ShowString((uint8_t*)"\n\t\tBluetooth Host");
		Monitor_ShowString((uint8_t*)"\n\t\tBT Name \t\t");
		Monitor_ShowString((uint8_t*)HooshYar_Setting.Device_Bluetooth.HOST_NAME);
		Monitor_ShowString((uint8_t*)"\n\t\tBT Address \t\t");
		Monitor_ShowString((uint8_t*)HooshYar_Setting.Device_Bluetooth.HOST_ADDRESS);
		Monitor_ShowString((uint8_t*)"\n\t\tBluetooth Pairing");
		Monitor_ShowString((uint8_t*)"\n\t\tDevice Name \t");
		Monitor_ShowString((uint8_t*)HooshYar_Setting.Device_Bluetooth.DEVICE_NAME);
		Monitor_ShowString((uint8_t*)"\n\t\tDevice Address \t");
		Monitor_ShowString((uint8_t*)HooshYar_Setting.Device_Bluetooth.DEVICE_ADDRESS);
		Monitor_ShowString((uint8_t*)"\n\t\tDevice Passkey \t");
		Monitor_ShowString((uint8_t*)HooshYar_Setting.Device_Bluetooth.DEVICE_PASSKEY);
		Monitor_ShowNewline();
		Monitor_ShowNewline();
	}
	uint16_t 						bufSize 		 = 128;
	uint8_t 				*		gsm_respBuf  = malloc(bufSize);
	char  					*		cmd;
	uint8_t 						userNo 				= MEM1_CheckSettingUserBtAddress((uint8_t*)HooshYar_Setting.Device_Bluetooth.DEVICE_ADDRESS);
	uint8_t 						prop 					= MEM1_CheckSettingUserProperties(userNo);
	
	if(userNo == USER_NUMBER_UNKOWN || (userNo > DEVICE_USER_COUNT - 1  && userNo != USER_NUMBER_ADMIN))
	{
		cmd = "AT+BTPAIR=1,0\r";
		SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,true);			{		free(gsm_respBuf);	}
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			Monitor_ShowNewline();
			Monitor_ShowDateTime();
			Monitor_ShowString((uint8_t*)"\tInvalid User No, Connection was Rejected\n");
		}
		return true;
	}
	if(!(prop & 0x80) || (prop & ACCESS_TYPE_ADMIN) == ACCESS_TYPE_NOTHING)
	{
		cmd = "AT+BTPAIR=1,0\r";
		SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,true);			{		free(gsm_respBuf);	}
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
		{
			Monitor_ShowNewline();
			Monitor_ShowDateTime();
			Monitor_ShowString((uint8_t*)"\tInvalid Bluetooth Device Address, Connection was Rejected\n");
		}
		return true;
	}
	cmd = "AT+BTPAIR=1,1\r";
	SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,cmd,GSM_OKEY,gsm_respBuf,bufSize,true);
	
	//char * at = strstr((char*)gsm_respBuf,cmd);
	//char * okey = strstr((char*)gsm_respBuf,GSM_OKEY);
	//if(at != NULL && okey != NULL && okey > at)
	//{
	//}
	if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
	{
		Monitor_ShowNewline();
		Monitor_ShowDateTime();
		Monitor_ShowString((uint8_t*)"\tValid Bluttooth Device Address was Detected\n");
	}
																																											{		free(gsm_respBuf);	}
	return true;
}
//1399-10-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_BTConnect(char * ptr)
{
	char * 											pairing 	= ptr + strlen ("+BTCONNECT: ") + 3;
	uint8_t 										idx 			= 0;
	bool 												found			=	false;
	memset((void*)HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_NAME, 0,BUF_SIZE_BT_HOST_NAME);
	memset((void*)HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_ADDRESS, 0,BUF_SIZE_BT_HOST_SERIAL);
	memset((void*)HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_TYPE, 0,BUF_SIZE_BT_HOST_PASS);
	while(*pairing != NULL)
	{
		if(*pairing == '\"')		{	found =	true;		pairing+=2; 	break;}
		HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_NAME[idx] = *pairing;
		idx ++;
		pairing  ++;
	}
	if(!found) {return false;}
	found=false;
	idx = 0;
	while(*pairing != NULL)
	{
		if(*pairing == ',')		{	found =	true;		pairing++; 	break;}
		HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_ADDRESS[idx] = *pairing;
		idx ++;
		pairing  ++;
	}
	pairing  ++;
	if(!found) {return false;}
	found=false;
	idx = 0;
	while(*pairing != NULL)
	{
		if(*pairing == '\r' || *pairing == '\"')	{	found =	true;		pairing++; 	break;}
		HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_TYPE[idx] = *pairing;
		idx ++;
		pairing  ++;
	}
	if(!found) {return false;}
	found=false;
	idx = 0;
	
	if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
	{
		Monitor_ShowString((uint8_t*)"\n\t\tDevice Connecting Name \t");
		Monitor_ShowString((uint8_t*)HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_NAME);
		Monitor_ShowString((uint8_t*)"\n\t\tDevice Connecting Address \t");
		Monitor_ShowString((uint8_t*)HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_ADDRESS);
		Monitor_ShowString((uint8_t*)"\n\t\tDevice Connecting Type \t");
		Monitor_ShowString((uint8_t*)HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_TYPE);
		Monitor_ShowNewline();
		Monitor_ShowNewline();
	}
	uint8_t 			userNo 					= MEM1_CheckSettingUserBtAddress((uint8_t*)HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_ADDRESS);
	uint8_t 			prop 						= MEM1_CheckSettingUserProperties(userNo);
	if(userNo == USER_NUMBER_UNKOWN || (userNo > DEVICE_USER_COUNT - 1  && userNo != USER_NUMBER_ADMIN))
	{
		return true;
	}
	if(!(prop & 0x80) || (prop & ACCESS_TYPE_ADMIN) == ACCESS_TYPE_NOTHING)
	{
		return true;
	}
	if(strstr("SPP",(void*)HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_TYPE))
	{
		HooshYar_Setting.Device_Bluetooth.DEVNAME_NU = 
		HooshYar_Setting.Device_Bluetooth.DEVADDR_NU = 
		HooshYar_Setting.Device_Bluetooth.DEVTYPE_NU = true;
		//Monitor_ShowString((uint8_t*)"\tValidated");
		////////////////////////////////////////////////////
		TRANSFER_FirstPacket(CONNECTION_TYPE_BT);
		////////////////////////////////////////////////////
	}
	return true;
}
//1399-10-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_BTDisconn(char * ptr)
{
	char * 											pairing 	= ptr + strlen ("+BTDISCONN: ") + 1;
	uint8_t 										idx 			= 0;
	bool 												found			=	false;
	
	//if(strstr("SPP",(void*)HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_TYPE))
	{
		HooshYar_Setting.Device_Bluetooth.DEVNAME_NU = 
		HooshYar_Setting.Device_Bluetooth.DEVADDR_NU = 
		HooshYar_Setting.Device_Bluetooth.DEVTYPE_NU = false;
		//BluetootCheckStep = 0;
	}
	while(*pairing != NULL)
	{
		if(*pairing == '\"')		{	found =	true;		pairing+=2; 	break;}
		HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_NAME[idx] = *pairing;
		idx ++;
		pairing  ++;
	}
	if(!found) {return false;}
	found=false;
	idx = 0;
	while(*pairing != NULL)
	{
		if(*pairing == ',')		{	found =	true;		pairing++; 	break;}
		HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_ADDRESS[idx] = *pairing;
		idx ++;
		pairing  ++;
	}
	pairing  ++;
	if(!found) {return false;}
	found=false;
	idx = 0;
	while(*pairing != NULL)
	{
		if(*pairing == '\r' || *pairing == '\"')	{	found =	true;		pairing++; 	break;}
		HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_TYPE[idx] = *pairing;
		idx ++;
		pairing  ++;
	}
	if(!found) {return false;}
	found=false;
	idx = 0;
	
	if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
	{
		Monitor_ShowString((uint8_t*)"\n\t\tDevice Disconnected Name \t");
		Monitor_ShowString((uint8_t*)HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_NAME);
		Monitor_ShowString((uint8_t*)"\n\t\tDevice Disconnected  Address \t");
		Monitor_ShowString((uint8_t*)HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_ADDRESS);
		Monitor_ShowString((uint8_t*)"\n\t\tDevice Disconnected  Type \t");
		Monitor_ShowString((uint8_t*)HooshYar_Setting.Device_Bluetooth.DEVICE_CONNECTED_TYPE);
		Monitor_ShowNewline();
		Monitor_ShowNewline();
	}
	
	return true;
}
//1399-10-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_BTConnecting(char * ptr)
{
	//Code Removed...
	return true;
}
bool SIMCOM_SIM808_BTNoAcpt(void)
{
	if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE)
	{
		Monitor_ShowNewline();
		Monitor_ShowDateTime();
		Monitor_ShowString((uint8_t*)"\tNo Access was Detected\n");
	}
	char * cmd = "AT+BTACPT=0\r";
	SIMCOM_SIM808_Transmit((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,true);
	
	return true;
}
//1399-10-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_BTSppData(char * ptr)
{
	//Code Removed...
	return true;
}
//1399-10-10 Behzad Asadi Isfahani as BAI
bool SIMCOM_SIM808_BTSppSend(void)
{
	uint16_t 	bufSize 			= BluetoothPacket.TxLen + 32;
	uint8_t * gsm_respBuf;
	uint8_t 	cmd [32] 			=	{0};
	
	gsm_respBuf = malloc(bufSize);
	if(gsm_respBuf  == NULL)	{		free(gsm_respBuf); return false;		}
	memset(gsm_respBuf, 		0,		bufSize);
	
	sprintf((char*)cmd,"AT+BTSPPSEND=%u\r",BluetoothPacket.TxLen);
	char * gsm_resp = SIMCOM_SIM808_TransmitReceive((uint8_t*)cmd,strlen((char*)cmd),TRANSMIT_DELAY,RECEIVE_DELAY,(char*)cmd,">",gsm_respBuf,bufSize,true);
	
	char * at = strstr((char*)gsm_respBuf,(char*)cmd);
	char * okey = strstr((char*)gsm_respBuf,">");
	if(at != NULL && okey != NULL && okey > at)
	{
		memset(gsm_respBuf,0,bufSize);
		if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE) {Monitor_ShowNewline();Monitor_ShowDateTime();Monitor_ShowString((uint8_t*)"\tBluetooth - Ready to send\n");}

		SIMCOM_SIM808_TransmitReceive((uint8_t*)BluetoothPacket.Tx,BluetoothPacket.TxLen,5000,RECEIVE_DELAY,"SEND OK",NULL,gsm_respBuf,bufSize,false);
		
		at = strstr((char*)gsm_respBuf,(char*)"SEND OK");
		if(at != NULL)
		{
			if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE) {Monitor_ShowNewline();Monitor_ShowDateTime();Monitor_ShowString((uint8_t*)"\tBluetooth - Data Sent\n");}
			free(gsm_respBuf);
			
			//Monitor_ShowString("\n\n\n----------------------------------SENT\n\n\n");
			return true;
		}
	}
	if(HooshYar_Setting.SHOW.SHOW_GSM_MESSAGE) {Monitor_ShowNewline();Monitor_ShowDateTime();Monitor_ShowString((uint8_t*)"\tBluetooth - DATA NOT SENT\n");}
	free(gsm_respBuf);
	
	//Monitor_ShowString("\n\n\n------------------------------------NOT SENT\n\n\n");
	return false;
}
//1399-10-10 Behzad Asadi Isfahani as BAI







///////////////////////////////////////////////




#include "monitor.h"

//1399-04-30 Behzad Asadi Isfahani as BAI
volatile bool monitorLockValue=false;
bool Monitor_PortLock(bool* value)
{
	bool init = *value;
	*value=true;
	return init;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void Monitor_Execute(uint8_t* buf,uint16_t bsize,uint16_t delay)
{
	//while(Monitor_PortLock((bool*)&monitorLockValue)==true){			osDelay(100);		}
	//osDelay(10);
	//-----------------------------------------------------//
	HAL_UART_Transmit(&huart1, buf, bsize,delay);
	//HAL_UART_Transmit_IT(&huart4, buf, bsize);
	//-----------------------------------------------------//
	//monitorLockValue=false;
	
	return;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void Monitor_ShowChar(uint8_t buf)
{
	Monitor_Execute(&buf,1,100);
	return;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void Monitor_ShowString(uint8_t* buf)
{	
	Monitor_Execute(buf,strlen((const char *) buf),1000);
	return;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void Monitor_ShowLimitedString(uint8_t* buf,uint16_t len)
{
	Monitor_Execute(buf,len,1000);
	return;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void Monitor_ShowNewline(void)
{
	Monitor_Execute((uint8_t*)"\n",1,100);
	return;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void Monitor_ShowDecimal(uint64_t number)
{
	uint8_t buftmp[32]={0};
	int ret = sprintf((char*)buftmp,"%llu",number);
	if(ret>0)	{Monitor_Execute(buftmp,ret,100);}
	return;
}

//1399-04-30 Behzad Asadi Isfahani as BAI
void Monitor_ShowHexDecimal(uint64_t number)
{
	uint8_t buftmp[32]={0};
	int ret = sprintf((char*)buftmp,"%08llX",number);
	if(ret>0)	{Monitor_Execute(buftmp,ret,1000);}
	return;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void Monitor_ShowFloat(double number)
{
	uint8_t buftmp[32]={0};
	int ret = sprintf((char*)buftmp,"%f",number);
	if(ret>0)	{Monitor_Execute(buftmp,ret,1000);}
	return;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void Monitor_ShowHexa(uint8_t* buf)
{
	uint8_t buftmp[4]={0};
	uint16_t idx = 0;
	while(*buf != 0)
	{
		if((idx+1)%16 == 0 ){		sprintf((char*)buftmp,"%02X\n",*buf);		} 
		else 								{		sprintf((char*)buftmp,"%02X ",*buf);		}
		Monitor_Execute(buftmp,3,1000);
		buf ++;
		idx ++;
		memset(buftmp,0,4);
	}
	return;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void Monitor_ShowHex(uint8_t* buf,uint16_t bsize)
{
	uint8_t buftmp[112]={0};
	uint16_t idx=0;
	uint16_t kdx=0;
	uint16_t ret=0;
	uint16_t condition=32;
	if(bsize>32)
	{
		ret = sprintf((char*)&buftmp[ret],"\r\n");
		for(kdx=0;kdx<(bsize/32);kdx++)
		{
			for(;idx<condition;idx++)
			{
				ret += sprintf((char*)&buftmp[ret],"%02X ",buf[idx]);
				if((idx+1)%16==0){
					ret += sprintf((char*)&buftmp[ret],"\r\n");
				}
			}
			Monitor_Execute(buftmp,ret,1000);
			memset(buftmp,0,112);
			ret=0;
			//idx+=32;
			condition+=32;
		}
		ret=0;
		for(idx=kdx*32;idx<bsize;idx++)
		{
			ret += sprintf((char*)&buftmp[ret],"%02X ",buf[idx]);
			if((idx+1)%16==0){
				ret += sprintf((char*)&buftmp[ret],"\r\n");
			}
		}
		ret += sprintf((char*)&buftmp[ret],"\r\n");
		Monitor_Execute(buftmp,ret,1000);
	}
	else
	{
		ret += sprintf((char*)&buftmp[ret],"\r\n");
		for(idx=kdx*32;idx<bsize;idx++)
		{
			ret += sprintf((char*)&buftmp[ret],"%02X ",buf[idx]);
			if((idx+1)%16==0){
				ret += sprintf((char*)&buftmp[ret],"\r\n");
			}
		}
		ret += sprintf((char*)&buftmp[ret],"\r\n");
		Monitor_Execute(buftmp,ret,1000);
	}
	return;
}
//1399-04-30 Behzad Asadi Isfahani as BAI
void Monitor_ShowDateTime(void)
{
	uint8_t dateTimetmp[32]={0};
	getDateTimeToString(NULL,NULL,dateTimetmp);
	Monitor_Execute((uint8_t*)dateTimetmp,strlen((char*)dateTimetmp),1000);
	return;
}


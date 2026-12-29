#include "AT45DBxxx.h"

//1399-07-20 Behzad Asadi Isfahani as BAI
static bool AT45dbxxxLockValue=false;
bool AT45dbxxx_PortLock(bool* value)
{
	bool init = *value;
	*value = true;
	return init;
}
//1399-07-20 Behzad Asadi Isfahani as BAI
void AT45dbxxx_Transmit(uint8_t* buf,uint16_t bsize,uint16_t delay,bool csAct1,bool csAct2)
{
	//////////////////////////////
	while(AT45dbxxx_PortLock(&AT45dbxxxLockValue)==true){			osDelay(1);		}
	//////////////////////////////
	if(csAct1)	{	HAL_GPIO_WritePin(SPI1_CS_GPIO_Port,SPI1_CS_Pin,GPIO_PIN_RESET);	}
	
	HAL_SPI_Transmit(&hspi1,buf,bsize,delay);
	
	if(csAct2)	{	HAL_GPIO_WritePin(SPI1_CS_GPIO_Port,SPI1_CS_Pin,GPIO_PIN_SET);		}
	//////////////////////////////
	AT45dbxxxLockValue = false;
	//////////////////////////////
	return;
}
//1399-07-20 Behzad Asadi Isfahani as BAI
void AT45dbxxx_TransmitReceive(uint8_t* bufTx,uint16_t bsizeTx,uint8_t* bufRx,uint16_t bsizeRx,uint16_t delay,bool csAct1,bool csAct2)
{
	if(bsizeRx <= bsizeTx) {	return ;	}
	//////////////////////////////
	while(AT45dbxxx_PortLock(&AT45dbxxxLockValue)==true){			osDelay(1);		}
	//////////////////////////////
	if(csAct1)	{	HAL_GPIO_WritePin(SPI1_CS_GPIO_Port,SPI1_CS_Pin,GPIO_PIN_RESET);	}
	
	HAL_SPI_TransmitReceive(&hspi1,bufTx,bufRx,bsizeTx + bsizeRx,delay);
	
	if(csAct2)	{	HAL_GPIO_WritePin(SPI1_CS_GPIO_Port,SPI1_CS_Pin,GPIO_PIN_SET);		}
	//////////////////////////////
	AT45dbxxxLockValue = false;
	//////////////////////////////
	return;
}
//1399-07-20 Behzad Asadi Isfahani as BAI
void AT45dbxxx_Resume(void)
{
	uint8_t data= 0xAB;
	AT45dbxxx_Transmit(&data,1,10,true,true);
	return;
}
//1399-07-20 Behzad Asadi Isfahani as BAI
AT45dbxxx_Status	AT45dbxxx_ReadStatus(void)
{
		uint8_t data= 0xD7;
		uint8_t tmp[3]={0};
		////////////////////
		AT45dbxxx_Resume();
		////////////////////
		
		AT45dbxxx_TransmitReceive(&data,1,tmp,3,2,true,true);
		//00 B4 88
		AT45dbxxx_Status stat;
		stat.RDY 									= (tmp[1] & 0x80)	== 0x80;
		stat.COMP_RESULT 					= (tmp[1] & 0x40)	== 0x40;
		stat.DENSITY							= (tmp[1] & 0x34);
		stat.SECTOR_PROTECT				= (tmp[1] & 0x02)	== 0x02;
		stat.PAGE_SIZE						= (tmp[1] & 0x01)	== 0x01;
		stat.RDY2									= (tmp[2] & 0x80)	== 0x80;
		stat.ERASE_PROG_ERROR			= (tmp[2] & 0x20)	== 0x20;
		stat.SECTOR_LOCKDOWN_EN		= (tmp[2] & 0x08)	== 0x08;
		stat.PROG_SUSPEND_2				= (tmp[2] & 0x04)	== 0x04;
		stat.PROG_SUSPEND_1				= (tmp[2] & 0x02)	== 0x02;
		stat.ERASE_SUSPEND				= (tmp[2] & 0x01)	== 0x01;
		
		if(false && HooshYar_Setting.SHOW.SHOW_MEM1_DEBUG)
		{
			Monitor_ShowNewline();
			Monitor_ShowDateTime();
			if((tmp[1] & 0x80) == 0x80) {		Monitor_ShowString((uint8_t*)	"\n\tDevice is ready\n");	}
			if((tmp[1] & 0x80) != 0x80) {		Monitor_ShowString((uint8_t*)	"\n\tDevice is busy with an internal operation\n");	}
			
			if((tmp[1] & 0x40) == 0x40) {		Monitor_ShowString((uint8_t*)	"\tMain memory page data does not match buffer data\n");	}
			if((tmp[1] & 0x40) != 0x40) {		Monitor_ShowString((uint8_t*)	"\tMain memory page data matches buffer data\n");	}
			
			if((tmp[1] & 0x34) == 0x34) {		Monitor_ShowString((uint8_t*)	"\t32-Mbit\n");	}
			
			if((tmp[1] & 0x02) == 0x02) {		Monitor_ShowString((uint8_t*)	"\tSector protection is enabled\n");	}
			if((tmp[1] & 0x02) != 0x02) {		Monitor_ShowString((uint8_t*)	"\tSector protection is disabled\n");	}
			
			if((tmp[1] & 0x01) == 0x01) {		Monitor_ShowString((uint8_t*)	"\tDevice is configured for “power of 2” binary page size (512 bytes)\n");	}
			if((tmp[1] & 0x01) != 0x01) {		Monitor_ShowString((uint8_t*)	"\tDevice is configured for standard DataFlash page size (528 bytes)\n");	}
			
			if((tmp[2] & 0x80) == 0x80) {		Monitor_ShowString((uint8_t*)	"\tDevice is ready\n");	}
			if((tmp[2] & 0x80) != 0x80) {		Monitor_ShowString((uint8_t*)	"\tDevice is busy with an internal operation\n");	}
			
			if((tmp[2] & 0x20) == 0x20) {		Monitor_ShowString((uint8_t*)	"\tErase or program error detected\n");	}
			if((tmp[2] & 0x20) != 0x20) {		Monitor_ShowString((uint8_t*)	"\tErase or program operation was successful\n");	}
			
			if((tmp[2] & 0x08) == 0x08) {		Monitor_ShowString((uint8_t*)	"\tSector Lockdown command is enabled\n");	}
			if((tmp[2] & 0x08) != 0x08) {		Monitor_ShowString((uint8_t*)	"\tSector Lockdown command is disabled\n");	}
			
			if((tmp[2] & 0x04) == 0x04) {		Monitor_ShowString((uint8_t*)	"\tA sector is program suspended while using Buffer 2\n");	}
			if((tmp[2] & 0x04) != 0x04) {		Monitor_ShowString((uint8_t*)	"\tNo program operation has been suspended while using Buffer 2\n");	}
			
			if((tmp[2] & 0x02) == 0x02) {		Monitor_ShowString((uint8_t*)	"\tA sector is program suspended while using Buffer 1\n");	}
			if((tmp[2] & 0x02) != 0x02) {		Monitor_ShowString((uint8_t*)	"\tNo program operation has been suspended while using Buffer 1\n");	}
			
			if((tmp[2] & 0x01) == 0x01) {		Monitor_ShowString((uint8_t*)	"\tA sector is erase suspended\n");	}
			if((tmp[2] & 0x01) != 0x01) {		Monitor_ShowString((uint8_t*)	"\tNo sectors are erase suspended\n");	}
		}		
		return stat;
}
//1399-07-20 Behzad Asadi Isfahani as BAI
void AT45dbxxx_ReadID(void)
{
		uint8_t data[] = {0x9f,0xa5,0xa5,};
		uint8_t tmp[5]={0};
		uint8_t show[64]={0};
		
		AT45dbxxx_TransmitReceive(data,3,tmp,5,2,true,true);
		//FF 1F 27 01 01 00
		
		if(HooshYar_Setting.SHOW.SHOW_MEM1_DEBUG)
		{
			Monitor_ShowNewline();
			Monitor_ShowDateTime();
			memset(show,0,64);
			sprintf((char*)show,"\n\tManufacturer ID : Adesto (%X)\n",tmp[1]);
			Monitor_ShowString(show);
			memset(show,0,64);
			sprintf((char*)show,"\tFamily Code : (%X)\n",tmp[2]>>5);
			Monitor_ShowString(show);
			memset(show,0,64);
			sprintf((char*)show,"\tDensity Code : (%X)\n",tmp[2]&0x1F);
			Monitor_ShowString(show);
			memset(show,0,64);
			sprintf((char*)show,"\tSub Code : (%X)\n",tmp[3]>>5);
			Monitor_ShowString(show);
			memset(show,0,64);
			sprintf((char*)show,"\tProduct Variant : (%X)\n",tmp[3]&0x1F);
			Monitor_ShowString(show);
			sprintf((char*)show,"\tRFU : (%X)\n",tmp[4]>>5);
			Monitor_ShowString(show);
			memset(show,0,64);
			sprintf((char*)show,"\tDevice Revision : (%X)\n",tmp[4]&0x1F);
			Monitor_ShowString(show);
		}
	return ;
}
//1399-07-20 Behzad Asadi Isfahani as BAI
bool AT45dbxxx_Init(void)
{
	AT45dbxxx_ReadID();
	AT45dbxxx_Status ret= AT45dbxxx_ReadStatus();
	if(ret.RDY && ret.RDY2)	{		return true;	}
	
	return false;
}
//1399-07-20 Behzad Asadi Isfahani as BAI
bool AT45dbxxx_IsBusy(uint32_t timeout)
{
	AT45dbxxx_Status status;
	uint32_t tmr = HAL_GetTick();
	while (HAL_GetTick() - tmr < timeout)
	{
		status = AT45dbxxx_ReadStatus();
		if(status.RDY && status.RDY2)	
		{			
			if(HooshYar_Setting.SHOW.SHOW_MEM1_DEBUG)
			{
				Monitor_ShowNewline();
				Monitor_ShowDateTime();
				Monitor_ShowString((uint8_t*)	"\tDevice is Ready\n");
			}
			return false;
		}
		osDelay(1);
	}	
	if(HooshYar_Setting.SHOW.SHOW_MEM1_DEBUG)
	{
		Monitor_ShowNewline();
		Monitor_ShowDateTime();
		Monitor_ShowString((uint8_t*)	"\tDevice is Busy\n");
	}
	return true;
}
//1399-07-20 Behzad Asadi Isfahani as BAI
uint8_t AT45dbxxx_EraseChip(void)
{
	//Code Removed...
	return false;	
}
//1399-07-20 Behzad Asadi Isfahani as BAI
bool AT45dbxxx_EraseSector(uint8_t sectorNo)
{
	//Code Removed...
	return false;	
}
//1399-07-20 Behzad Asadi Isfahani as BAI
bool AT45dbxxx_ErasePage(uint16_t pageNo)
{
	//Code Removed...
	return false;	
}
//1399-07-20 Behzad Asadi Isfahani as BAI
bool AT45dbxxx_WriteBytesThB1(uint8_t* buf,uint16_t bsize,uint16_t pageNo, uint16_t byteNo)
{
	//Code Removed...
	return false;	
}
//1399-07-20 Behzad Asadi Isfahani as BAI
bool AT45dbxxx_ReadMain(uint8_t* buf,uint16_t bsize,uint16_t pageNo, uint16_t byteNo)
{
	//Code Removed...
	return false;	
}
//1399-07-20 Behzad Asadi Isfahani as BAI
bool AT45dbxxx_ReadContinues(uint8_t* buf,uint16_t bsize,uint16_t pageNo, uint16_t byteNo)
{
	//Code Removed...
	return false;	
}
//1399-07-20 Behzad Asadi Isfahani as BAI
bool AT45dbxxx_ReadModifyWrite(uint8_t* buf,uint16_t bsize,uint16_t pageNo, uint16_t byteNo)
{
	//Code Removed...
	return false;	
}
//1399-07-20 Behzad Asadi Isfahani as BAI
void AT45dbxxx_AutoPageRewrite()
{
	
}
//1399-07-20 Behzad Asadi Isfahani as BAI
bool AT45dbxxx_ReadSecurityReg(uint8_t* buf)
{
	//Code Removed...
	return false;	
}
/////////////////////////////////////////



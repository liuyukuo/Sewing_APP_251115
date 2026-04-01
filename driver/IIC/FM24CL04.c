/*****************************************************************************
* Copyright 2020 浙江
* All right reserved
*
*文件名称：FM24CL04.h
*
*文件标识：
*摘    要：spi初始化
*
*
*当前版本：1.0
*作   者：Liu
*日   期：2020-11-17
*编译环境：E:\Program Files (x86)\Source Insigtht\Source Insigtht4
*
*历史信息：
******************************************************************************/
#include "stdint.h"
#include "string.h"
#include "delay.h"
#include "iic.h"
#include "FM24CL04.h"
#include "main.h"
#include "ToeTechnology.h"
#include "fsmc.h"
#include "SPI3.h"
#include "CanWork.h"
#include "powerstep.h"
#include "DeviceCtrl.h"


//电机恢复
void SetBMQToStep(unsigned s_QueryMotorID,int iMotorEdPos);
/*********************************函数定义*************************************
*函数名称：void FM24_WriteOneByte(u8 addr, u8 data)
*输入参数：u8 addr, u8 data
*输出参数：空
*功能：向设备FM24写一个数据
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
WriteReadState FM24_WriteOneByte(u8 addr, u8 data,u8 block)
{
	IIC_Start_Signal();    //发送起始信号
    if(block==0)
    {  
	  IIC_Write_Byte(0xA4);   //设备地址 第0块
    }
    else
    {
      IIC_Write_Byte(0xA6);   //设备地址 第一块
     }  
	if (IIC_Wait_Ack() == Ack_Fail) //等待应答信号
	{
		IIC_Stop_Signal();
		return WriteRead_Fail;     /*没有应答信号退出，并返回失败*/
	}

	IIC_Write_Byte(addr);   //字节地址
	if (IIC_Wait_Ack() == Ack_Fail)
	{
		IIC_Stop_Signal();
		return WriteRead_Fail;     /*没有应答信号退出，并返回失败*/
	}

	IIC_Write_Byte(data);   //字节
	if (IIC_Wait_Ack() == Ack_Fail)
	{
		IIC_Stop_Signal();
		return WriteRead_Fail;     /*没有应答信号退出，并返回失败*/
	}
	IIC_Stop_Signal();  //停止信号
	return WriteRead_Success;
}

/*********************************函数定义*************************************
*函数名称：u8 FM24_ReadOneByte(u8 addr)
*输入参数：u8 addr
*输出参数：u8 DataFromFm24
*功能：从设备FM24读一个数据
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
WriteReadState FM24_ReadOneByte(u8 addr, u8 *DataFromFm24, u16 Size,u8 block)
{
  	unsigned int i;
	IIC_Start_Signal();    //发送起始信号
    if(block==0)
    {  
	  IIC_Write_Byte(0xA4);	//设备地址
    }
    else
    {
      IIC_Write_Byte(0xA6);	//设备地址
     }  
	if (IIC_Wait_Ack() == Ack_Fail) //等待应答信号
	{
		IIC_Stop_Signal();
		return WriteRead_Fail;     /*没有应答信号退出，并返回失败*/
	}

	IIC_Write_Byte(addr);	//字节地址
	if (IIC_Wait_Ack() == Ack_Fail) //等待应答信号
	{
		IIC_Stop_Signal();
		return WriteRead_Fail;     /*没有应答信号退出，并返回失败*/
	}
//	IIC_Stop_Signal(); //2024.9.4
	IIC_Start_Signal();    //第二次发送起始信号
    if(block==0)
    {  
	  IIC_Write_Byte(0xA5);	//第二次设备地址--此时改为读模式
    }
    else
    {
       IIC_Write_Byte(0xA7);	//第二次设备地址--此时改为读模式
     }  
	if (IIC_Wait_Ack() == Ack_Fail) //等待应答信号
	{
		IIC_Stop_Signal();
		return WriteRead_Fail;     /*没有应答信号退出，并返回失败*/
	}
    i=0;
    while(1)
	{
        *DataFromFm24 = IIC_Read_Byte(addr);
        i++;
        DataFromFm24++;
        if(i>=Size)
        {
           IIC_NAck_Signal(); //1
           	IIC_Stop_Signal();
           break;
         }  
        else
        {
          IIC_Ack_Signal();//0 
         }  
    }
	IIC_Stop_Signal();

	return WriteRead_Success;
}
/*********************************函数定义*************************************
*函数名称：u8 FM24_WriteMultByte(u8 WriteAddr,u8 *WriteData,u8 WriteDataSize)
*输入参数：u8 WriteAddr,u8 *WriteData,u8 WriteDataSize
*输出参数：空
*功能：从设备FM24写多个数据
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
WriteReadState FM24_WriteMultByte(u8 WriteAddr, u8 *WriteData, u8 WriteDataSize,u8 block)
{
  if(WriteDataSize != 0) //2024.9.3
  {   
	IIC_Start_Signal();    //发送起始信号
    if(block==0)
    {  
        IIC_Write_Byte(0xA4);   //设备地址
    }
    else
    {
       IIC_Write_Byte(0xA6);   //设备地址
     }  
	if (IIC_Wait_Ack() == Ack_Fail) //等待应答信号
	{
		IIC_Stop_Signal();
		return WriteRead_Fail;     /*没有应答信号退出，并返回失败*/
	}

	IIC_Write_Byte(WriteAddr);   //字节地址
	if (IIC_Wait_Ack() == Ack_Fail)
	{
		IIC_Stop_Signal();
		return WriteRead_Fail;     /*没有应答信号退出，并返回失败*/
	}

	while (WriteDataSize != 0)
	{
		IIC_Write_Byte(*WriteData);
		//    FM24_WriteOneByte(WriteAddr,*WriteData);
		//    WriteAddr++;
		if (IIC_Wait_Ack() == Ack_Fail) //等待应答信号
		{
			IIC_Stop_Signal();
			return WriteRead_Fail;     /*没有应答信号退出，并返回失败*/
		}
		WriteData++;
		WriteDataSize--;
	}
   IIC_Stop_Signal();   //2024.9.4
	return WriteRead_Success;
  }
}

/*********************************函数定义*************************************
*函数名称：void FM24_ReadMultByte(u8 ReadAddr,u8 *ReadData,u8 ReadDataSize)
*输入参数：u8 ReadAddr,u8 *ReadData,u8 ReadDataSize
*输出参数：空
*功能：从设备FM24读多个数据
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
WriteReadState FM24_ReadMultByte(u8 ReadAddr, u8 *ReadData, u16 ReadDataSize,u8 block)
{
  int iResult;
  		iResult=FM24_ReadOneByte(ReadAddr, ReadData,ReadDataSize,block);
        /*
	while (ReadDataSize)
	{
		FM24_ReadOneByte(ReadAddr, ReadData,ReadDataSize);
		ReadAddr++;
		ReadData++;
		ReadDataSize--;
	}
        
        
        */
      if(iResult!=0)
      {
        return -1;
      }
      
	return WriteRead_Success;
}

//断电数据保存
void PowerDownSave(void)
{
	u8 i = 0, n = 0;
	int iTempCrcCode = 0;     //临时校验码
	u8 CodeHigh = 0, CodeLow = 0;

	u8 OutDataArray[64] = {0};    //掉电数据总数组
	u8 OutValArray[3] = {0};      //掉电气阀信息
	u8 OutSigArray[6] = {0};      //掉电信号信息
	s16 OutEncArry[8] = {0};   //掉电编码器信息
	int OutMotorArray[8] = {0};   //掉电电机位置信息

	OutDataArray[n++] = 1;   //是否需要读取上次的状态 0不需要.1 需要
	OutDataArray[n++] = s_SewingStep;   //步序
	OutDataArray[n++] = s_SewingMode;   //缝头模式
	OutDataArray[n++] = s_SewNeedleCount;  //缝头步数

	CmdReadDataReg(OutValArray, 3);           //气阀数据获取    
    
	memcpy(OutDataArray + n, OutValArray, 3); //气阀数据装填
	n += 3;

	Get_ExitSignal(OutSigArray);              //信号数据获取
	memcpy(OutDataArray + n, OutSigArray, 6); //信号数据装填
	n += 6;

	for (i = 0; i < 8; i++)                  //获取编码器的值
	{
		OutEncArry[i] = Get_Encoder(i) + EncMendValue[i];
	}
	memcpy(OutDataArray + n, OutEncArry, 16); //编码器位置装填
	n += 16;

	for (i = 0; i < 8; i++)                   //获取12组电机数据
	{
		OutMotorArray[i] = MotorControl_GetPosition(i);  //电机位置
	}
	memcpy(OutDataArray + n, OutMotorArray, 32); //电机位置装填
	n += 32;

	for (i = 0; i < 64; i++)                   //计算检验码
	{
		iTempCrcCode += OutDataArray[i];
	}

	CodeLow = iTempCrcCode & 0x00FF;
	CodeHigh  = iTempCrcCode & 0xFF00;

	OutDataArray[62] = CodeLow;  //校验码低位
	OutDataArray[63] = CodeHigh;  //校验码高位
    //test
	for (i = 0; i < 64; i++)                   //计算检验码
	{
		 OutDataArray[i]=i+1;
	}
  //  OutDataArray[0]=0x11;
	FM24_WriteMultByte(0 , OutDataArray , 64,0);
}
//2024.9.19 
//上电掉电参数初始化
int WriteAllPowerSaveInfoPower(void)
{
	int i, k, iResult;
	unsigned int iCRC = 0;
	unsigned long lngTemp;
	unsigned char bTempContext[256] = {0};
 /*   
 	for (i = 0; i < 256; i++)
    {
      bTempContext[i]=i+1;
    
    }  
  */  
    PowerDown_Stop();  
     i=0;
    bTempContext[i++]=WorkInfo.cPowerWorkState;
    bTempContext[i++]=WorkInfo.cSewActionState;
    bTempContext[i++]=WorkInfo.cSewCurrMode;    
    bTempContext[i++]=WorkInfo.cSewSysState;    
    bTempContext[i++]=WorkInfo.cEmageStop;        
    bTempContext[i++]=WorkInfo.cSewNNum;           
    bTempContext[i++]=WorkInfo.cSewNNumSpeed;       
    bTempContext[i++]=WorkInfo.cSewback;  
    
     bTempContext[i++]=WorkInfo.PD_TecModeBkp;  
     bTempContext[i++]=WorkInfo.PDStopState;  
    // 8
    bTempContext[i++]=s_SewWorkState;  

    
    bTempContext[i++]=s_ExtiStopState;  
    bTempContext[i++]=s_StepStopState;  
    bTempContext[i++]=s_SewRreFinshStep;  
    bTempContext[i++]=s_StepTecMode;   
    bTempContext[i++]=s_MotorFaultFlag;      
    bTempContext[i++]=s_SigFaultFlag;  
    bTempContext[i++]=s_SewEmgState;
    bTempContext[i++]=s_SpecialAlarmType;  
    bTempContext[i++]=s_SewResetState; 
    
    //18  
    bTempContext[i++]=s_SewingStep;  
    bTempContext[i++]=s_CheckStatePro;  
    bTempContext[i++]=s_SewNeedleCount;  
    bTempContext[i++]=s_SewRunCount;

     //2024.9.14   
    bTempContext[i++]=s_SewResetStep;
    bTempContext[i++]=s_SewStartStep;
    bTempContext[i++]=s_SewEndStep;
    bTempContext[i++]=s_SewResetStartStep;  
    bTempContext[i++]=s_SewResetEndStep;
    bTempContext[i++]=s_SewBigStep;    
    bTempContext[i++]=s_SewingMode;
    bTempContext[i++]=SewingNeedleNum;

    
    //2024.9.18
    bTempContext[i++]=PulseNumAfter;    
      //电机机状态  
       for(k=0;k<9;k++)
      {
         bTempContext[i++]=StepMotoRunInfo[k].MotorStatus;
      }    
    lngTemp=PulseNum;
	bTempContext[i++] = lngTemp & 0x000000FF;
	bTempContext[i++] = (UCHAR)((lngTemp & 0x0000FF00) >> 8);
	bTempContext[i++] = (UCHAR)((lngTemp & 0x00FF0000) >> 16);
	bTempContext[i++] = (UCHAR)((lngTemp & 0xFF000000) >> 24);

    lngTemp=SewPlateMovePos;
	bTempContext[i++] = lngTemp & 0x000000FF;
	bTempContext[i++] = (UCHAR)((lngTemp & 0x0000FF00) >> 8);
	bTempContext[i++] = (UCHAR)((lngTemp & 0x00FF0000) >> 16);
	bTempContext[i++] = (UCHAR)((lngTemp & 0xFF000000) >> 24); 

    lngTemp=SewPlateMoveSteps;    
	bTempContext[i++] = lngTemp & 0x000000FF;
	bTempContext[i++] = (lngTemp & 0x0000FF00) >> 8;

      
      
      
 //气阀恢复
      bTempContext[i++]=s_ValveData[0];
      bTempContext[i++]=s_ValveData[1];  
      bTempContext[i++]=s_ValveData[2];
      bTempContext[i++]=s_ValveData[3];     
     
            
 //编码器恢复   
      for(k=0;k<9;k++)
      {
        lngTemp=StepMotoRunInfo[k].iMotorRunPos;
    //    lngTemp = bTempContext[i++];
        bTempContext[i++] = lngTemp & 0x000000FF;
        bTempContext[i++] = (UCHAR)((lngTemp & 0x0000FF00) >> 8);
        bTempContext[i++] = (UCHAR)((lngTemp & 0x00FF0000) >> 16);
        bTempContext[i++] = (UCHAR)((lngTemp & 0xFF000000) >> 24); 
            
      }  
    
      lngTemp=StepMotoRunInfo[2].iMotorBMQ;      
      bTempContext[i++] = lngTemp & 0x000000FF;
      bTempContext[i++] = (lngTemp & 0x0000FF00) >> 8;
      
      lngTemp=StepMotoRunInfo[4].iMotorBMQ;        
      bTempContext[i++] = lngTemp & 0x000000FF;
      bTempContext[i++] = (lngTemp & 0x0000FF00) >> 8;
      

      lngTemp=StepMotoRunInfo[5].iMotorBMQ;      
      bTempContext[i++] = lngTemp & 0x000000FF;
      bTempContext[i++] = (lngTemp & 0x0000FF00) >> 8;      


      lngTemp=StepMotoRunInfo[7].iMotorBMQ;      
      bTempContext[i++] = lngTemp & 0x000000FF;
      bTempContext[i++] = (lngTemp & 0x0000FF00) >> 8;      
    
 	iCRC = 0;
	for (i = 0; i < 150; i++)
	{
		iCRC = iCRC + bTempContext[i];
	}
	bTempContext[i++] = (iCRC & 0x00FF);
	bTempContext[i++] = (iCRC & 0xFF00) >> 8;

	//共能记录252个字节
	//写正本
    
    //2024.9.22 写第一块
	for (i = 0; i < 152; i++)  //2024.9.8 252
	{
		//如果将写入的和已写入的不相同，则重新写入
	//	if (bTempContext[i] != WorkInfo.bFerroData[i])
		{
			iResult = FM24_WriteOneByte(i,bTempContext[i],0);//(164, i, 1, bTempContext + i); //2018.4.28  Drv_Ferro_Write
			if (iResult!=0)
			{
				return -1;
			}
		}
	}   
    //2024.9.22 写第二块备份
  	for (i = 0; i < 152; i++)  //2024.9.8 252
	{
		//如果将写入的和已写入的不相同，则重新写入
	//	if (bTempContext[i] != WorkInfo.bFerroData[i])
		{
			iResult = FM24_WriteOneByte(i,bTempContext[i],1);//(164, i, 1, bTempContext + i); //2018.4.28  Drv_Ferro_Write
			if (iResult!=0)
			{
				return -1;
			}
		}
	}     
    memcpy(WorkInfo.bFerroData, bTempContext, 256);
	//WriteAllWorkFerroInfo(bTempContext);
	return 0;
}
//=================================掉电保护参数=============================//
//写所有的掉电保护参数
int WriteAllPowerSaveInfo(void)
{
	int i, k, iResult;
	unsigned int iCRC = 0;
	unsigned long lngTemp;
	unsigned char bTempContext[256] = {0};
 /*   
 	for (i = 0; i < 256; i++)
    {
      bTempContext[i]=i+1;
    
    }  
  */  
    PowerDown_Stop();  
     i=0;
    bTempContext[i++]=WorkInfo.cPowerWorkState;
    bTempContext[i++]=WorkInfo.cSewActionState;
    bTempContext[i++]=WorkInfo.cSewCurrMode;    
    bTempContext[i++]=WorkInfo.cSewSysState;    
    bTempContext[i++]=WorkInfo.cEmageStop;        
    bTempContext[i++]=WorkInfo.cSewNNum;           
    bTempContext[i++]=WorkInfo.cSewNNumSpeed;       
    bTempContext[i++]=WorkInfo.cSewback;  
    
     bTempContext[i++]=WorkInfo.PD_TecModeBkp;  
     bTempContext[i++]=WorkInfo.PDStopState;  
    // 8
    bTempContext[i++]=s_SewWorkState;  

    
    bTempContext[i++]=s_ExtiStopState;  
    bTempContext[i++]=s_StepStopState;  
    bTempContext[i++]=s_SewRreFinshStep;  
    bTempContext[i++]=s_StepTecMode;   
    bTempContext[i++]=s_MotorFaultFlag;      
    bTempContext[i++]=s_SigFaultFlag;  
    bTempContext[i++]=s_SewEmgState;
    bTempContext[i++]=s_SpecialAlarmType;  
    bTempContext[i++]=s_SewResetState; 
    
    //18  
    bTempContext[i++]=s_SewingStep;  
    bTempContext[i++]=s_CheckStatePro;  
    bTempContext[i++]=s_SewNeedleCount;  
    bTempContext[i++]=s_SewRunCount;

     //2024.9.14   
    bTempContext[i++]=s_SewResetStep;
    bTempContext[i++]=s_SewStartStep;
    bTempContext[i++]=s_SewEndStep;
    bTempContext[i++]=s_SewResetStartStep;  
    bTempContext[i++]=s_SewResetEndStep;
    bTempContext[i++]=s_SewBigStep;    
    bTempContext[i++]=s_SewingMode;
    bTempContext[i++]=SewingNeedleNum;

    
    //2024.9.18
    bTempContext[i++]=PulseNumAfter;    
      //电机机状态  
       for(k=0;k<9;k++)
      {
         bTempContext[i++]=StepMotoRunInfo[k].MotorStatus;
      }    
    lngTemp=PulseNum;
	bTempContext[i++] = lngTemp & 0x000000FF;
	bTempContext[i++] = (UCHAR)((lngTemp & 0x0000FF00) >> 8);
	bTempContext[i++] = (UCHAR)((lngTemp & 0x00FF0000) >> 16);
	bTempContext[i++] = (UCHAR)((lngTemp & 0xFF000000) >> 24);

    lngTemp=SewPlateMovePos;
	bTempContext[i++] = lngTemp & 0x000000FF;
	bTempContext[i++] = (UCHAR)((lngTemp & 0x0000FF00) >> 8);
	bTempContext[i++] = (UCHAR)((lngTemp & 0x00FF0000) >> 16);
	bTempContext[i++] = (UCHAR)((lngTemp & 0xFF000000) >> 24); 

    lngTemp=SewPlateMoveSteps;    
	bTempContext[i++] = lngTemp & 0x000000FF;
	bTempContext[i++] = (lngTemp & 0x0000FF00) >> 8;

      
      
      
 //气阀恢复
      bTempContext[i++]=s_ValveData[0];
      bTempContext[i++]=s_ValveData[1];  
      bTempContext[i++]=s_ValveData[2];
      bTempContext[i++]=s_ValveData[3];     
     
            
 //编码器恢复   
      for(k=0;k<8;k++)
      {
        lngTemp=StepMotoRunInfo[k].iMotorRunPos;
    //    lngTemp = bTempContext[i++];
        bTempContext[i++] = lngTemp & 0x000000FF;
        bTempContext[i++] = (UCHAR)((lngTemp & 0x0000FF00) >> 8);
        bTempContext[i++] = (UCHAR)((lngTemp & 0x00FF0000) >> 16);
        bTempContext[i++] = (UCHAR)((lngTemp & 0xFF000000) >> 24); 
            
      }  
      //风门 结束位置  2024.10.13
        lngTemp=StepMotoRunInfo[8].MotorValueEnd;  
    //    lngTemp = bTempContext[i++];
        bTempContext[i++] = lngTemp & 0x000000FF;
        bTempContext[i++] = (UCHAR)((lngTemp & 0x0000FF00) >> 8);
        bTempContext[i++] = (UCHAR)((lngTemp & 0x00FF0000) >> 16);
        bTempContext[i++] = (UCHAR)((lngTemp & 0xFF000000) >> 24); 
        
      
    
      lngTemp=StepMotoRunInfo[2].iMotorBMQ;      
      bTempContext[i++] = lngTemp & 0x000000FF;
      bTempContext[i++] = (lngTemp & 0x0000FF00) >> 8;
      
      lngTemp=StepMotoRunInfo[4].iMotorBMQ;        
      bTempContext[i++] = lngTemp & 0x000000FF;
      bTempContext[i++] = (lngTemp & 0x0000FF00) >> 8;
      

      lngTemp=StepMotoRunInfo[5].iMotorBMQ;      
      bTempContext[i++] = lngTemp & 0x000000FF;
      bTempContext[i++] = (lngTemp & 0x0000FF00) >> 8;      


      lngTemp=StepMotoRunInfo[7].iMotorBMQ;      
      bTempContext[i++] = lngTemp & 0x000000FF;
      bTempContext[i++] = (lngTemp & 0x0000FF00) >> 8;      
    
 	iCRC = 0;
	for (i = 0; i < 150; i++)
	{
		iCRC = iCRC + bTempContext[i];
	}
	bTempContext[i++] = (iCRC & 0x00FF);
	bTempContext[i++] = (iCRC & 0xFF00) >> 8;

	//共能记录252个字节
	//写正本
	for (i = 0; i < 152; i++)  //2024.9.8 252
	{
		//如果将写入的和已写入的不相同，则重新写入
		if (bTempContext[i] != WorkInfo.bFerroData[i])
		{
			iResult = FM24_WriteOneByte(i,bTempContext[i],0);//(164, i, 1, bTempContext + i); //2018.4.28  Drv_Ferro_Write
			if (iResult!=0)
			{
				return -1;
			}
		}
	}   
    //2024.9.22 写第二块备份
 	for (i = 0; i < 152; i++)  //2024.9.8 252
	{
		//如果将写入的和已写入的不相同，则重新写入
		if (bTempContext[i] != WorkInfo.bFerroData[i])
		{
			iResult = FM24_WriteOneByte(i,bTempContext[i],1);//(164, i, 1, bTempContext + i); //2018.4.28  Drv_Ferro_Write
			if (iResult!=0)
			{
				return -1;
			}
		}
	}      
    memcpy(WorkInfo.bFerroData, bTempContext, 256);
	//WriteAllWorkFerroInfo(bTempContext);
	return 0;
}

//解析电源保护参数st
int ReadAllPowerSaveInfo(void)
{
  	unsigned int iCRC = 0;
	int i, k, iResult;
	unsigned long lngTemp;
	unsigned char bTempContext[256] = { 0 };
	iResult = FM24_ReadMultByte(0 , bTempContext , 256,0); //ReadAllWorkFerroInfo(bTempContext);
    
    
	iCRC = 0;
	for (i = 0; i < 150; i++)
	{
		iCRC = iCRC + bTempContext[i];
	}

	iCRC = iCRC & 0xFFFF;
	if (bTempContext[i] + bTempContext[i + 1] * 256 != iCRC)
	{
       //2024.9.22 读备份区
        iResult = FM24_ReadMultByte(0 , bTempContext , 256,1);
       	iCRC = 0;
        for (i = 0; i < 150; i++)
        {
            iCRC = iCRC + bTempContext[i];
        }
        iCRC = iCRC & 0xFFFF;
	    if (bTempContext[i] + bTempContext[i + 1] * 256 != iCRC)
        {  
      
            memcpy(WorkInfo.bFerroData, bTempContext, 256);
            return -1;
        }
        else
        {
                //2024.9.22 写第一块
            for (i = 0; i < 152; i++)  //2024.9.8 252
            {
                //如果将写入的和已写入的不相同，则重新写入
            //	if (bTempContext[i] != WorkInfo.bFerroData[i])
                {
                    iResult = FM24_WriteOneByte(i,bTempContext[i],0);//(164, i, 1, bTempContext + i); //2018.4.28  Drv_Ferro_Write
                    if (iResult!=0)
                    {
                        return -1;
                    }
                }
            }                  
        }  
		/*
		Drv_Ferro_Read(1,0,252,bTempContext);

		iCRC=0;
		for(i=0;i<250;i++)
		{
			iCRC=iCRC+bTempContext[i];
		}

		if(bTempContext[i]+bTempContext[i+1]*256!=iCRC)
		{
			memcpy(ReadContext,bTempContext,256);
			return -1;
		}
		*/
	}
    else
    { 
 
        //2024.9.22 写第二块备份
        for (i = 0; i < 152; i++)  //2024.9.8 252
        {
            //如果将写入的和已写入的不相同，则重新写入
        //	if (bTempContext[i] != WorkInfo.bFerroData[i])
            {
                iResult = FM24_WriteOneByte(i,bTempContext[i],1);//(164, i, 1, bTempContext + i); //2018.4.28  Drv_Ferro_Write
                if (iResult!=0)
                {
                    return -1;
                }
            }
        }    
    
    }
    
    i=0;
    WorkInfo.cPowerWorkState=bTempContext[i++];
    if(bTempContext[0]!=0xaa) // 不用掉电
    {
      WorkInfo.cPowerWorkState=0x55;
      WriteAllPowerSaveInfoPower();   //初始化掉电数据
      return -1;
    
    }    
    
    WorkInfo.cSewActionState=bTempContext[i++];
    WorkInfo.cSewCurrMode=bTempContext[i++];    
    WorkInfo.cSewSysState=bTempContext[i++];    
    WorkInfo.cEmageStop=bTempContext[i++];        
    WorkInfo.cSewNNum=bTempContext[i++];           
    WorkInfo.cSewNNumSpeed=bTempContext[i++];       
    WorkInfo.cSewback=bTempContext[i++];  
    
    WorkInfo.PD_TecModeBkp=bTempContext[i++];  
    WorkInfo.PDStopState=bTempContext[i++];  
    
    // 8
    s_SewWorkState=bTempContext[i++];  
    s_SewWorkState=2;    //急停
    
    s_ExtiStopState=bTempContext[i++];  
    s_StepStopState=bTempContext[i++];  
    s_SewRreFinshStep=bTempContext[i++];  
    s_StepTecMode=bTempContext[i++];   
    s_MotorFaultFlag=bTempContext[i++];      
    s_SigFaultFlag=bTempContext[i++];  
    s_SewEmgState=bTempContext[i++];
    s_SpecialAlarmType=bTempContext[i++];  
    s_SewResetState=bTempContext[i++]; 
    //2024.9.23
    s_MotorFaultFlag=0;
    s_SigFaultFlag=0;
    s_MotorZeroFlag=0;
    s_MotorOutFlag=0;
    s_SpecialAlarmType=0;

 //   s_SewResetState=2;//急停状态 复位
    //18  
    s_SewingStep=bTempContext[i++];  
    s_CheckStatePro=bTempContext[i++];  
    s_CheckStatePro=0; //2024.9.24
    
    s_SewNeedleCount=bTempContext[i++];  
    s_SewRunCount=bTempContext[i++];
 //2024.9.14 
    s_SewResetStep=bTempContext[i++];  //2025.8.9  要为0 不然新的复位不执行
    s_SewStartStep=bTempContext[i++];
    s_SewEndStep=bTempContext[i++];
    s_SewResetStartStep=bTempContext[i++];  
    s_SewResetEndStep=bTempContext[i++];
    s_SewBigStep=bTempContext[i++];
    //2025.8.28 数据错乱 屏蔽 bTempContext[i++]，位置错误，数据乱了
    
    s_SewStartStep=0;//bTempContext[i++];
    s_SewEndStep=0;//bTempContext[i++];
    s_SewResetStartStep=0;//bTempContext[i++];  
    s_SewResetEndStep=0;//bTempContext[i++];

    
     s_SewingMode=bTempContext[i++];
     
     SewingNeedleNum=bTempContext[i++];
     
    //2024.9.18
    PulseNumAfter=bTempContext[i++];      
     
 //    Step = (s_SewBigStep <= 3) ? s_SewingStep : s_SewResetStep;
    if((s_SewBigStep==0)&&(s_SewingStep==0))
    {
      s_SewResetState=0;
      s_SewWorkState=1;    //
    }     
    else
    {
       s_SewResetState=2;
     }  
    ///*
    if (s_StepTecMode == MachTecAction)
    {
      s_SewStartStep=s_SewingStep;
      s_SewEndStep=s_SewingStep;//s_SewStartStep;
      
     }  
     else if (s_StepTecMode == BasResetMode)   
     {
      s_SewResetStartStep=s_SewResetStep;
      s_SewResetEndStep=s_SewResetStep;//s_SewResetStartStep;
     }   
    else if (s_StepTecMode == SewResetMode)
    {
      s_SewResetStartStep=s_SewResetStep;
      s_SewResetEndStep=s_SewResetStep;//s_SewResetStartStep;
      
     } 
    else if (s_StepTecMode == SewCheckMode)
	{
      
    } 
//2025.10.26    s_StepTecMode=NoTeching;
  //  */
    //电机机状态  
       for(k=0;k<9;k++)
      {
         StepMotoRunInfo[k].MotorStatus=bTempContext[i++];;
      }    

    lngTemp = bTempContext[i++];
	lngTemp += bTempContext[i++] * 256;
	lngTemp += bTempContext[i++] * 256 * 256;
	lngTemp += bTempContext[i++] * 256 * 256 * 256;
    PulseNum=lngTemp;

    lngTemp = bTempContext[i++];
	lngTemp += bTempContext[i++] * 256;
	lngTemp += bTempContext[i++] * 256 * 256;
	lngTemp += bTempContext[i++] * 256 * 256 * 256;    
    SewPlateMovePos=lngTemp;
    
 	lngTemp = bTempContext[i++];
	lngTemp += bTempContext[i++] * 256;
    SewPlateMoveSteps=lngTemp;


      
 //气阀恢复
      s_ValveData[0]=bTempContext[i++];
      s_ValveData[1]=bTempContext[i++];  
      s_ValveData[2]=bTempContext[i++];
      s_ValveData[3]=bTempContext[i++];     
     
      
      SewSewEV_Send(s_ValveData,4); //2023.2.26
      DelayMS(5);
      SewSewEV_Send(s_ValveData,4); //2023.2.26
      memcpy(s_ValveDataPre, s_ValveData, 4); //2022.8.25
            
 //编码器恢复   
      for(k=0;k<8;k++)
      {
            lngTemp = bTempContext[i++];
            lngTemp += bTempContext[i++] * 256;
            lngTemp += bTempContext[i++] * 256 * 256;
            lngTemp += bTempContext[i++] * 256 * 256 * 256;    
            StepMotoRunInfo[k].iMotorRunPos=lngTemp;
            
      }  
      //2024.10.13  风门结束位置
        lngTemp = bTempContext[i++];
        lngTemp += bTempContext[i++] * 256;
        lngTemp += bTempContext[i++] * 256 * 256;
        lngTemp += bTempContext[i++] * 256 * 256 * 256;    
        StepMotoRunInfo[8].MotorValueEnd=lngTemp;
        
   //   s_WindCurPos=StepMotoRunInfo[8].MotorValueEnd;//iMotorRunPos; //风门  2024.10.13
        
      lngTemp = bTempContext[i++];
	  lngTemp += bTempContext[i++] * 256;
      StepMotoRunInfo[2].iMotorBMQ=lngTemp;
      
       lngTemp = bTempContext[i++];
	  lngTemp += bTempContext[i++] * 256;
      StepMotoRunInfo[4].iMotorBMQ=lngTemp;     
      
      lngTemp = bTempContext[i++];
	  lngTemp += bTempContext[i++] * 256;
      StepMotoRunInfo[5].iMotorBMQ=lngTemp;      
      
      lngTemp = bTempContext[i++];
	  lngTemp += bTempContext[i++] * 256;
      StepMotoRunInfo[7].iMotorBMQ=lngTemp;      
      
      
      Set_Encoder(2,StepMotoRunInfo[2].iMotorBMQ);   
      SetBMQToStep(2,StepMotoRunInfo[2].iMotorBMQ);  
      
      Set_Encoder(4,StepMotoRunInfo[4].iMotorBMQ);    
      SetBMQToStep(4,StepMotoRunInfo[4].iMotorBMQ);    
      
      
      Set_Encoder(5,StepMotoRunInfo[5].iMotorBMQ);
      SetBMQToStep(5,StepMotoRunInfo[5].iMotorBMQ);       
      
      Set_Encoder(7,StepMotoRunInfo[7].iMotorBMQ);    
      SetBMQToStep(7,StepMotoRunInfo[7].iMotorBMQ);  
      
      
       MotorControl_SetParam(0,Powerstep01_1_ABS_POS, StepMotoRunInfo[0].iMotorRunPos);
       MotorControl_SetParam(1,Powerstep01_1_ABS_POS, StepMotoRunInfo[1].iMotorRunPos);    
       MotorControl_SetParam(3,Powerstep01_1_ABS_POS, StepMotoRunInfo[3].iMotorRunPos);      
       
       MotorControl_SetParam(6,Powerstep01_1_ABS_POS, StepMotoRunInfo[6].iMotorRunPos);
       
       //风门归零  2024.10.13
       TestWindSetHome();
       if(StepMotoRunInfo[8].MotorValueEnd!=0)
       {  
            WindPosCtrl(StepMotoRunInfo[8].MotorValueEnd);
       }
    //   s_WindCurPos=StepMotoRunInfo[8].iMotorRunPos;    
       
       
   //=====  
       WorkInfo.cPowerSucces=1; //成功
	memcpy(WorkInfo.bFerroData, bTempContext, 256);
	return 0;    
}    
//电机恢复
void SetBMQToStep(unsigned s_QueryMotorID,int iMotorEdPos)
{
  
        if(iMotorEdPos>0x8000)  //2023.4.18
        {
          iMotorEdPos=-(0xffff-iMotorEdPos);
        
         }  
        //继续进行  当前的重新做
        //编码器的值送到位置
        //获取当前位置
        if(s_QueryMotorID==SewPlateMotor)  //2023.3.16
        {
            if (JudgeStepDir(s_QueryMotorID) == 1)
            {                          
                MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (-iMotorEdPos * SewCLK / 1000));
            }
            else
            {
                MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (iMotorEdPos * SewCLK / 1000));
            }                        
        
        }  
        else
        {
            if (JudgeStepDir(s_QueryMotorID) == 1)
            {                          
                MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (-iMotorEdPos * 10 / 25)); //-65532
            }
            else
            {
                MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (iMotorEdPos * 10 / 25));
            }
        }


}

  /*
void PowerDownRecover(void)
{
 // return; //2022.8.25

	u8 i = 0, n = 0;
	int iTempCrcCode = 0;     //临时校验码
	u8 CodeHigh = 0, CodeLow = 0;

	u8 OutDataArray[64] = {0};  //掉电数据总数组
	u8 OutValArray[3] = {0};    //掉电编码器信息
	u8 OutSigArray[6] = {0};    //掉电编码器信息
	s16 OutEncArry[8] = {0};	//掉电编码器信息
	int OutMotorArray[8] = {0}; //掉电编码器信息
	u8 TmpExitSig[6] = {0};   //存放外部信号

    u8 OutDataArray1[64] = {0};  //掉电数据总数组	
    FM24_ReadMultByte(0 , OutDataArray  , 64,0);
    

    
	if (OutDataArray[n++] != 1)  //先判断是否需要恢复数据,不需要(就是0的话)就退出
	{
		return;
	}
	else
	{
//		FM24_WriteOneByte(0, 0); //标志位清零
	}

	for (i = 0; i < 62; i++)         //判断校验码是否正确
	{
		iTempCrcCode += OutDataArray[i];
	}

	CodeLow = iTempCrcCode & 0x00FF;
	CodeHigh = iTempCrcCode & 0xFF00;

	if (  (CodeLow != OutDataArray[62]) || (CodeHigh != OutDataArray[63]) ) // 不正确退出
	{
		return;   // 请手动复位
	}

	s_SewingStep = OutDataArray[n++];   // 步序
	s_SewingMode = OutDataArray[n++];   // 缝头模式
	s_SewNeedleCount = OutDataArray[n++];  // 缝头步数

	memcpy( OutValArray, OutDataArray + n, 3); // 气阀信息取出
	n += 3;
	memcpy( OutSigArray, OutDataArray + n, 6); // 信号信息取出
	n += 6;
	memcpy( OutEncArry, OutDataArray + n, 16); //编码器信息取出
	n += 16;
	memcpy( OutMotorArray, OutDataArray + n, 32); //电机位置取出
	n += 32;

	ChangeValveByData(OutValArray, 4); //气阀信息恢复
	Delayms(500);

	Get_ExitSignal(TmpExitSig); //获取外部信号
	for (i = 0; i < 6; i++)
	{
		if (TmpExitSig[i] != OutSigArray[i]) //如果存储信号和当前外部信号不一样
		{
			return; //请手动复位
		}
	}

	memcpy(EncMendValue, OutEncArry, 16); //编码器信息恢复

	for (i = 0; i < 8; i++) //电机动作信息恢复
	{
		MotorControl_SetParam(i, Powerstep01_1_ABS_POS, OutMotorArray[i]);
	}
      
}
    */














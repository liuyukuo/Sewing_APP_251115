#include "HardTest.h"
#include "stm32f10x.h"
#include "powerstep.h"
#include "motorcontrol.h"
#include "iic.h"
#include "FM24CL04.h"
#include "driver.h"
#include "zeropoint.h"
#include "rs485.h"


static  u8 DATAFm24[256];
static  u8 WTDATA[10]= {1,2,3,4,5,6,7,8,9,10};;
static  u8  RFDATA[255]= {0};



void  HardTest(void)
{
    IIC_Test();  //IIC测试函数
    SPI_Test();  //SPI通讯测试(驱动powerstep芯片)
    Motor8818_Test(); //8818芯片的电机测试
    AlarmTest();//输入报警信号检测
    ModbusTest();//Modbus通讯测试
    ServoMotor();//伺服速度检测
}

void  IIC_Test(void)
{
    FM24_WriteOneByte(100, 125);          //往某一个地址发一个字节
    FM24_ReadOneByte(100,DATAFm24);   //从某地址读一个字节

    FM24_WriteMultByte(200,WTDATA,10);   //往某一个地址发多(10)个字节
    FM24_ReadMultByte(200,RFDATA,10);    //从某地址读多个字节

}

void  SPI_Test(void)
{
    u16 pos;

    BSP_MotorControl_Move(0, FORWARD, 16000);                                      /*电机0正转16000步*/

    BSP_MotorControl_WaitWhileActive(0);                                            /*等待电机0停转*/

    delay_ms(1000);                                                                /*延时1S*/

    BSP_MotorControl_Move(0, BACKWARD, 16000);                                      /*设备0，正转，步数16000*/

    BSP_MotorControl_WaitWhileActive(0);                                            /*等待电机0停止*/


    delay_ms(2000);                                                                /*延时2S*/

    BSP_MotorControl_GoTo(0,-6400);                                                   /*运行到-6400位置*/

    BSP_MotorControl_WaitWhileActive(0);                                             /*等待电机停止*/

    pos = BSP_MotorControl_GetPosition(0);                                           /*获取当前位置*/

    if (pos == -6400)
    {
        BSP_MotorControl_SetMark(0);                                                    /*在当前位置设置标记*/
    }

    delay_ms(2000);                                                                  //延时2S

    BSP_MotorControl_GoTo(0,6400);                                             /*运行到-6400位置*/

    BSP_MotorControl_WaitWhileActive(0);                                       /*等待电机停止*/

    pos = BSP_MotorControl_GetPosition(0);                                     /*获取当前位置*/

    delay_ms(2000);

    BSP_MotorControl_GoMark(0);                             /*运行到上述标记位置*/

    BSP_MotorControl_WaitWhileActive(0);                      /*等待电机停止*/

    pos = BSP_MotorControl_GetPosition(0);                    /*获取当前位置*/

    delay_ms(2000);

    BSP_MotorControl_CmdSoftHiZ(0);                             /*请求缓慢停止保持使能？？？？？？？？？？？？*/

    BSP_MotorControl_WaitWhileActive(0);

    delay_ms(2000);

    BSP_MotorControl_CmdRun(0,FORWARD, Speed_rmin_to_Par(1000));    /*电机0以1000r/min的速度正转*/
    delay_ms(2000);

    BSP_MotorControl_HardStop(0);                 /*请求立即停止*/
    BSP_MotorControl_WaitWhileActive(0);

    delay_ms(2000);

    BSP_MotorControl_GoTo(0,20000);                 /*运行到20000*/
    delay_ms(2000);

    BSP_MotorControl_CmdSoftStop(0);                /*设备0缓慢停止*/
    BSP_MotorControl_WaitWhileActive(0);

    delay_ms(2000);

    BSP_MotorControl_CmdGetParam(0, 0x1F);           /*调用数据，进行中断？*/

    BSP_MotorControl_CmdHardHiZ(0);                 /*电源失能*/
    delay_ms(2000);

    BSP_MotorControl_CmdStepClock(0, FORWARD);       /*使能Powerstep01步进时钟模式，使能电源桥*/

    delay_ms(1000);

    BSP_MotorControl_StartStepClock(333);             /*以333HZ的频率使能步进时钟*/

    delay_ms(2000);

    BSP_MotorControl_StopStepClock();                 /*失能步进时钟*/

    delay_ms(2000);

    while(1)
    {
        BSP_MotorControl_GoTo(0, -6400);            /*去到位置-6400*/

        BSP_MotorControl_WaitWhileActive(0);

        BSP_MotorControl_GoTo(0,6400);              /*去到位置6400*/

        BSP_MotorControl_WaitWhileActive(0);
    }


}

void  Motor8818_Test(void)
{
    m8818_param(1,1,1000,800);
    Driver_Move(&Stepper); //电机0正转2圈

    m8818_param(1,0,1000,400);
    Driver_Move(&Stepper); //电机0反转1圈

    GoHomePoint(1);//电机1回原点
}

void  AlarmTest(void)
{
    GetStateOfDevice();
}

void ModbusTest(void)   //Modbus测试函数
{
    RS485_RW_Reg(0x01,READ_Reg,0XC9,0X01);	        //读寄存器  向地址为01的从机发送读命令

    //RS485_RW_Reg(0x01,WRITE_Reg,0XC9,0x03);	//写寄存器  向地址为01的从机发送写命令
}
void   ServoMotor(void)   //伺服速度控制测试函数
{
    Speed_Dir_Send(200,0); //第一个参数是200转每分钟，第二个参数是电机方向
}






#ifndef __SPI_H
#define __SPI_H
#include "stm32f10x.h"


#define SPI1_SCK_PIN           (GPIO_Pin_5)
#define SPI1_CS_PIN            (GPIO_Pin_4)
#define SPI1_MISO_PIN          (GPIO_Pin_6)
#define SPI1_MOSI_PIN          (GPIO_Pin_7)
#define Powerstep01_1_Reset_PIN  (GPIO_Pin_12)

#define SPI2_SCK_PIN           (GPIO_Pin_13)
#define SPI2_CS_PIN            (GPIO_Pin_12)
#define SPI2_MISO_PIN          (GPIO_Pin_14)
#define SPI2_MOSI_PIN          (GPIO_Pin_15)
#define Powerstep01_2_Reset_PIN  (GPIO_Pin_2)


#define Receive_Buffer_Not_Empty1      (0x0001)
#define Receive_Buffer_Empty1          (0x0000)
#define Transmit_Buffer_Empty1         (0x0002)
#define Transmit_Buffer_Not_Empty1     (0x0000)

#define Receive_Buffer_Not_Empty2      (0x0001)
#define Receive_Buffer_Empty2          (0x0000)
#define Transmit_Buffer_Empty2         (0x0002)
#define Transmit_Buffer_Not_Empty2     (0x0000)


#define CR1_CRCEN_Set1        ((uint16_t)0x2000)
#define CR1_CRCEN_Reset1      ((uint16_t)0xDFFF)

#define CR1_CRCEN_Set2        ((uint16_t)0x2000)
#define CR1_CRCEN_Reset2      ((uint16_t)0xDFFF)

typedef enum 
{
  SPI1_OK       = 0x00,
  SPI1_ERROR    = 0x01,
  SPI1_BUSY     = 0x02,
  SPI1_TIMEOUT  = 0x03
} Spi1_StatusTypeDef;

typedef enum 
{
  SPI2_OK       = 0x00,
  SPI2_ERROR    = 0x01,
  SPI2_BUSY     = 0x02,
  SPI2_TIMEOUT  = 0x03
} Spi2_StatusTypeDef;
   

void Controler_Spi1_Init(void);
void Controler_Spi1_GPIO_Init(void);
void spi1_Init(void);
void Powerstep01_1_1_Init(uint8_t nbDevices);
uint8_t BSP_MotorControlBoard1_SpiWriteBytes(uint8_t *pByteToTransmit, uint8_t *pReceivedByte, uint8_t nbDevices);
Spi1_StatusTypeDef  SPI_TransmitReceive1(SPI_TypeDef *SPIx, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size);
u8 SPI2_ReadWriteByte(u8 TxData);

void Controler_Spi2_Init(void);
void Controler_Spi2_GPIO_Init(void);
void spi2_Init(void);
void Powerstep01_2_2_Init(uint8_t nbDevices);
uint8_t BSP_MotorControlBoard2_SpiWriteBytes(uint8_t *pByteToTransmit, uint8_t *pReceivedByte, uint8_t nbDevices);
Spi2_StatusTypeDef  SPI_TransmitReceive2(SPI_TypeDef *SPIx, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size);
u8 SPI2_ReadWriteByte(u8 TxData);
void valve_Reset(void);

void Sock_toe_technology(void);

#endif

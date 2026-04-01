#ifndef   __LED_H
#define   __LED_H

#include "sys.h"

typedef enum{
  Degree0 = 0x00 ,
  Degree1 = 0x01 ,
  Degree2 = 0x02 ,
  Degree3 = 0x03 ,
  Degree4 = 0x04
}LEDDEGREE;


#define LED1  PCout(4)
#define LED2  PCout(5)
#define LED3  PBout(0)
#define LED4  PBout(1)
#define LED5  PEout(11)
#define PINB4 PBout(7)

void LED_Init(void);
//±³¾°µÆÁÁ¶Èµ÷½Ú
void BackLedLevel(LEDDEGREE Degree);


#endif
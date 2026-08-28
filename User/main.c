#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"

uint8_t KeyNum = 0;

int main (void)
{
	OLED_Init();
	OLED_Clear();
	
	OLED_ShowChar(1,1,'A');
	OLED_ShowString(1,3,"Hellow World ?");
	OLED_ShowNum(2,1,12345,5);
	OLED_ShowSignedNum(2,7,-99,2);
	OLED_ShowSignedNum(2,12,99,2);
	OLED_ShowHexNum(3,1,0xAA55,4);
	OLED_ShowBinNum(4,1,0xAA55,16);
	
	
	while(1)
	{
		
		  
	}
}

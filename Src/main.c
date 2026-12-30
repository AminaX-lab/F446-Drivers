#include <stdint.h>
#include <stm32f446xx.h>
#include <stdio.h>
#include "main.h"
#include "gpio.h"
#include "usart.h"
#include "timer.h"
#include "util.h"
#include "onewire.h"
#include "my_test.h"
#include "my_app.h"

/* 1 = signal carré 5 kHz
 * 2 = trame Reset + 0xCC toutes les 10 ms */
#define TEST_MODE   1

/*ONEWIRE_PINOUT my_OneWire = {
	.port = GPIOC,
	.pin = 7
};*/

int main(void)
{
	FPU_Init();
	GPIO_Init();
	USART2_Init();
	SYSTICK_Init();
	ONEWIRE_Init(&my_OneWire);



	while(1){

		//TEST_OneWire_Reset(&my_OneWire);
		SYSTICK_Delay(5000);
		TEST_OneWire_WritingByte(&my_OneWire, 0xAA);
		SYSTICK_Delay(1000);



		/*TEST_OneWire_DetectPresence(&my_OneWire);
		SYSTICK_Delay(1000);

		TEST_DS18B20_Temperature(&my_OneWire);
		SYSTICK_Delay(1000);
*/


	}
}

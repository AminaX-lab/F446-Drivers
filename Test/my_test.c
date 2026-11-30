#include "my_test.h"

void TEST_OneWire_Reset(ONEWIRE_PINOUT* onewire_pinout){
	ONEWIRE_Reset(onewire_pinout);
	printf("[TEST] Reset DS18B20");
}

void TEST_OneWire_WritingByte(ONEWIRE_PINOUT *onewire_pinout, uint8_t data) {
	ONEWIRE_WriteByte(onewire_pinout, data);
	printf("[TEST] Writing %#x\n", data);
	//ONEWIRE_Reset(onewire_pinout);
}

void TEST_OneWire_DetectPresence(ONEWIRE_PINOUT *onewire_pinout) {
	uint8_t detection = ONEWIRE_Reset(onewire_pinout);

	if (detection == 0) {
		printf("[TEST] DS18B20 detecte \n\r");
	}
	else {
		printf("[TEST] Aucune Detection \n\r");
	}

}


void TEST_DS18B20_Temperature(ONEWIRE_PINOUT* onewire_pinout){

	float temp = DS18B20_GetTemperature(onewire_pinout);

	if (temp < -100.0) {
		printf("[TEST] Lecture impossible\r\n");
	} else {
		int entier = (int)temp;
		int decimales = (int)((temp - entier) * 100);
		if (decimales < 0) {
			decimales = -decimales;
		}
		printf("[TEST] Temperature : %d.%02d C\r\n", entier, decimales);
	}
}

#include "my_app.h"
#include <stdio.h>

SPI_PINOUT my_SPI1 = {
	.instance = SPI1,
	.sck  = { .port = GPIOA, .pin = 5 },
	.miso = { .port = GPIOA, .pin = 6 },
	.mosi = { .port = GPIOA, .pin = 7 },
	.ss   = { .port = GPIOB, .pin = 6 },
};

ONEWIRE_PINOUT my_OneWire = {
	.port = GPIOC,
	.pin = 7
};

/*M_PINOUT LED_BLUE = {
		.port = GPIOA,
		.pin  = 0
};*/

/*M_PINOUT LED_VERTE = {
		.port = GPIOA,
		.pin  = 1
};

M_PINOUT LED_ROUGE = {
		.port = GPIOA,
		.pin  = 4
};*/


TEMP_ETAT MY_APP_Temperature(void){

	TEMP_ETAT etat;

	float temp = DS18B20_GetTemperature(&my_OneWire);

	if (temp < -100.0) {

		printf("[APP] Lecture impossible\r\n");
		return ETAT_ERREUR;
	}

	int entier = (int)temp;
	int decimales = (int)((temp-entier)*100);
	if (decimales < 0){
		decimales = - decimales;
	}
	printf("[APP] Temperature : %d.%02d C\r\n",entier, decimales);


	//Controle Etat
	if (temp < SEUIL_FROID){
		etat = ETAT_FROID;
	}
	else if (temp > SEUIL_CHAUD){
		etat = ETAT_CHAUD;
	}
	else {
		etat = ETAT_NORMAL;
	}

	//Allumer LED

return etat;
}
/*void MY_handle_led(TEMP_ETAT etat){

	//GPIO_ResetPin(LED_BLUE.port, LED_BLUE.pin); //TODO a changer
	GPIO_ResetPin(LED_VERTE.port, LED_VERTE.pin);
	GPIO_ResetPin(LED_ROUGE.port, LED_ROUGE.pin);

	if (etat == ETAT_FROID){
		//GPIO_SetPin(LED_BLUE.port, LED_BLUE.pin); //TODO a changer
	}
	else if (etat == ETAT_CHAUD){
		GPIO_SetPin(LED_ROUGE.port, LED_ROUGE.pin);
	}
	else if (etat == ETAT_NORMAL){
		GPIO_SetPin(LED_VERTE.port, LED_VERTE.pin);
	}
}*/



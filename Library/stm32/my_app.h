
#ifndef MY_APP_H_
#define MY_APP_H_

#include "gpio.h"
#include "ds18b20.h"
#include "led.h"
#include "spi.h"

#define SEUIL_FROID   22.0
#define SEUIL_CHAUD   25.0

extern ONEWIRE_PINOUT my_OneWire;
/*extern M_PINOUT LED_BLUE;
extern M_PINOUT LED_VERTE;
extern M_PINOUT LED_ROUGE;*/

extern SPI_PINOUT my_SPI1;


typedef enum {
	ETAT_FROID,
	ETAT_NORMAL,
	ETAT_CHAUD,
	ETAT_ERREUR
} TEMP_ETAT;


TEMP_ETAT MY_APP_Temperature(void);
void MY_handle_led(TEMP_ETAT etat);


#endif /* MY_APP_H_ */

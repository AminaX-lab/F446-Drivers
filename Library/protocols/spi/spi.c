#include <stddef.h>
#include "spi.h"

static SPI_PINOUT* spi1_pinout = NULL;   // invisible hors de ce fichier

void SPI1_Init(SPI_PINOUT* pinout){
	spi1_pinout = pinout;
	SPI_HW_Init(spi1_pinout);
}

uint8_t SPI1_TransmitReceive(uint8_t spiData){
	if (spi1_pinout == NULL) return 0xFF;    // init oubliée
	return SPI_HW_TransferByte(spi1_pinout, spiData);
}

void SPI1_ResetSS(void){
	if (spi1_pinout == NULL) return;
	SPI_GPIO_ResetSS(spi1_pinout);
}

void SPI1_SetSS(void){
	if (spi1_pinout == NULL) return;
	SPI_GPIO_SetSS(spi1_pinout);
}

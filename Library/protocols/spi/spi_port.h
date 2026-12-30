#ifndef SPI_PORT_H_
#define SPI_PORT_H_

#include <stdint.h>

typedef struct {
	void*   port;
	uint8_t pin;
} SPI_PIN;

typedef struct {
	void*   instance;
	SPI_PIN sck;
	SPI_PIN miso;
	SPI_PIN mosi;
	SPI_PIN ss;
} SPI_PINOUT;

void    SPI_HW_Init(SPI_PINOUT* pinout);
uint8_t SPI_HW_TransferByte(SPI_PINOUT* pinout, uint8_t data);
void    SPI_GPIO_ResetSS(SPI_PINOUT* pinout);
void    SPI_GPIO_SetSS(SPI_PINOUT* pinout);

#endif

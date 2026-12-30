#ifndef SPI_H_
#define SPI_H_

#include <stdint.h>
#include "spi_port.h"

void    SPI1_Init(SPI_PINOUT* pinout);     // ajoutée : lie le bus à sa configuration
uint8_t SPI1_TransmitReceive(uint8_t spiData);   // imposée
void    SPI1_ResetSS(void);                      // imposée
void    SPI1_SetSS(void);                        // imposée

#endif

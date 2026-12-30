#ifndef ONEWIRE_PORT_H_
#define ONEWIRE_PORT_H_

#include <stdint.h>

typedef struct {
	void*   port;
	uint8_t pin;
} ONEWIRE_PINOUT;

void    ONEWIRE_GPIO_Init(ONEWIRE_PINOUT* pinout);
void    ONEWIRE_GPIO_ResetPin(ONEWIRE_PINOUT* pinout);
void    ONEWIRE_GPIO_SetPin(ONEWIRE_PINOUT* pinout);
uint8_t ONEWIRE_GPIO_ReadPin(ONEWIRE_PINOUT* pinout);

void    ONEWIRE_DELAY_Us(uint32_t us);

void    ONEWIRE_IRQ_Disable(void);
void    ONEWIRE_IRQ_Enable(void);

#endif

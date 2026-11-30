#include "onewire.h"
#define ONEWIRE_INTERNAL_PULLUP   0


void ONEWIRE_Init(ONEWIRE_PINOUT *my_pinout) {

	/* 1. Ligne relâchée (niveau haut) avant de passer en sortie */
	GPIO_SetPin(my_pinout->port, my_pinout->pin);

	/* 2. Sortie open-drain */
	my_pinout->port->OTYPER |= (1U << my_pinout->pin);

	/* 3. Pull-up : interne ou externe */
	my_pinout->port->PUPDR &= ~(3U << (my_pinout->pin * 2));
	if (ONEWIRE_INTERNAL_PULLUP == 1) {
		my_pinout->port->PUPDR |= (1U << (my_pinout->pin * 2));
	}

	/* 4. Mode sortie */
	my_pinout->port->MODER &= ~(3U << (my_pinout->pin * 2));
	my_pinout->port->MODER |=  (1U << (my_pinout->pin * 2));

	/* 5. Compteur de cycles pour les délais en µs */
	DWT_Init();
}

uint8_t ONEWIRE_Reset(ONEWIRE_PINOUT *my_pinout) {

	GPIO_ResetPin(my_pinout->port, my_pinout->pin);
	DWT_Delay(480); //Time to set at low

	GPIO_SetPin(my_pinout->port, my_pinout->pin);

	DWT_Delay(70);

	uint8_t result = GPIO_ReadPin(my_pinout->port, my_pinout->pin);

	DWT_Delay(410);


	return result;
}

void ONEWIRE_WriteOne(ONEWIRE_PINOUT *my_pinout) {
	GPIO_ResetPin(my_pinout->port, my_pinout->pin);
	DWT_Delay(6);

	GPIO_SetPin(my_pinout->port, my_pinout->pin);
	DWT_Delay(64);
}

void ONEWIRE_WriteZero(ONEWIRE_PINOUT *my_pinout) {
	GPIO_ResetPin(my_pinout->port, my_pinout->pin);

	DWT_Delay(60);

	GPIO_SetPin(my_pinout->port, my_pinout->pin);
	DWT_Delay(10);
}

void ONEWIRE_WriteByte(ONEWIRE_PINOUT *my_pinout, uint8_t data) {

	for (uint8_t i = 0; i < 8; i++) {
		if ((data >> i) & 1U) {
			ONEWIRE_WriteOne(my_pinout);
		} else {
			ONEWIRE_WriteZero(my_pinout);
		}
	}
}

uint8_t ONEWIRE_ReadBit(ONEWIRE_PINOUT *my_pinout) {
	GPIO_ResetPin(my_pinout->port, my_pinout->pin);
	DWT_Delay(6);

	GPIO_SetPin(my_pinout->port, my_pinout->pin);
	DWT_Delay(9);

	uint8_t result = GPIO_ReadPin(my_pinout->port, my_pinout->pin);
	DWT_Delay(55);

	return result;

}

uint8_t ONEWIRE_ReadByte(ONEWIRE_PINOUT* my_pinout) {
	uint8_t m_byte = 0; //Need to Init
	for (uint8_t i = 0; i < 8; i++) {
		m_byte |= (ONEWIRE_ReadBit(my_pinout) & 0x01U) << i;

	}
	return m_byte;
}


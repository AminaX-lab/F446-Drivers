#include "onewire_port.h"
#include <stm32f446xx.h>
#include "gpio.h"
#include "timer.h"

#define ONEWIRE_INTERNAL_PULLUP  1

void ONEWIRE_GPIO_Init(ONEWIRE_PINOUT* my_pinout){
	GPIO_TypeDef* gpio = (GPIO_TypeDef*)my_pinout->port;

	GPIO_SetPin(gpio, my_pinout->pin);

	/* 2. Sortie open-drain */
	gpio->OTYPER |= (1U << my_pinout->pin);

	/* 3. Pull-up : interne ou externe */
	gpio->PUPDR &= ~(3U << (my_pinout->pin * 2));
	if (ONEWIRE_INTERNAL_PULLUP == 1) {
		gpio->PUPDR |= (1U << (my_pinout->pin * 2));
	}

	/* 4. Mode sortie */
	gpio->MODER &= ~(3U << (my_pinout->pin * 2));
	gpio->MODER |=  (1U << (my_pinout->pin * 2));

	/* 5. Compteur de cycles pour les délais en µs */
	DWT_Init();
}

void ONEWIRE_GPIO_ResetPin(ONEWIRE_PINOUT* pinout){
	GPIO_ResetPin((GPIO_TypeDef*)pinout->port, pinout->pin);
}

void ONEWIRE_GPIO_SetPin(ONEWIRE_PINOUT* pinout){
	GPIO_SetPin((GPIO_TypeDef*)pinout->port, pinout->pin);
}

uint8_t ONEWIRE_GPIO_ReadPin(ONEWIRE_PINOUT* pinout){
	return GPIO_ReadPin((GPIO_TypeDef*)pinout->port, pinout->pin);
}

void ONEWIRE_DELAY_Us(uint32_t us){
	DWT_Delay(us);
}


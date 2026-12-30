#include "spi_port.h"
#include <stm32f446xx.h>
#include "main.h"
#include "gpio.h"

/* ---------- Helpers internes ---------- */

/* GPIOA..GPIOH sont espacés de 0x400 : l'index donne le bit dans AHB1ENR */
static void GPIO_EnableClock(GPIO_TypeDef* gpio){
	uint32_t index = ((uintptr_t)gpio - GPIOA_BASE) / 0x400U;
	RCC->AHB1ENR |= (1U << index);
}

static void SPI_EnableClock(SPI_TypeDef* spi){
	if      (spi == SPI1) RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
	else if (spi == SPI2) RCC->APB1ENR |= RCC_APB1ENR_SPI2EN;
	else if (spi == SPI3) RCC->APB1ENR |= RCC_APB1ENR_SPI3EN;
	else if (spi == SPI4) RCC->APB2ENR |= RCC_APB2ENR_SPI4EN;
}

/* AF par défaut sur F446 : SPI1/2/4 → AF5, SPI3 → AF6 */
static uint8_t SPI_GetAF(SPI_TypeDef* spi){
	return (spi == SPI3) ? 6U : 5U;
}

static void SPI_GPIO_ConfigAF(SPI_PIN* p, uint8_t af){
	GPIO_TypeDef* gpio = (GPIO_TypeDef*)p->port;
	uint8_t reg   = p->pin / 8;          // AFR[0] : broches 0-7, AFR[1] : 8-15
	uint8_t shift = (p->pin % 8) * 4;    // 4 bits par broche

	GPIO_EnableClock(gpio);
	gpio->MODER    &= ~(BITMASK_2BITS << (p->pin * 2));
	gpio->MODER    |=  (ALT_MODE      << (p->pin * 2));
	gpio->AFR[reg] &= ~(BITMASK_4BITS << shift);
	gpio->AFR[reg] |=  ((uint32_t)af  << shift);
}

static void SPI_GPIO_ConfigSS(SPI_PINOUT* pinout){
	GPIO_TypeDef* gpio = (GPIO_TypeDef*)pinout->ss.port;

	GPIO_EnableClock(gpio);
	SPI_GPIO_SetSS(pinout);              // niveau haut AVANT de passer en sortie
	gpio->MODER &= ~(BITMASK_2BITS << (pinout->ss.pin * 2));
	gpio->MODER |=  (OUTPUT_MODE   << (pinout->ss.pin * 2));
}

/* ---------- Contrat spi_port.h ---------- */

void SPI_HW_Init(SPI_PINOUT* pinout){
	SPI_TypeDef* spi = (SPI_TypeDef*)pinout->instance;
	uint8_t af = SPI_GetAF(spi);

	/* 1. Broches */
	SPI_GPIO_ConfigAF(&pinout->sck,  af);
	SPI_GPIO_ConfigAF(&pinout->miso, af);
	SPI_GPIO_ConfigAF(&pinout->mosi, af);
	SPI_GPIO_ConfigSS(pinout);

	/* 2. Périphérique */
	SPI_EnableClock(spi);
	spi->CR1  = 0;                              // SPE=0, mode 0, 8 bits, MSB first
	spi->CR1 |= SPI_CR1_MSTR;
	spi->CR1 |= SPI_CR1_SSM | SPI_CR1_SSI;
	spi->CR1 |= SPI_CR1_BR_0 | SPI_CR1_BR_1;    // /16 → 1 MHz
	spi->CR1 |= SPI_CR1_SPE;
}

uint8_t SPI_HW_TransferByte(SPI_PINOUT* pinout, uint8_t data){
	SPI_TypeDef* spi = (SPI_TypeDef*)pinout->instance;

	while (!(spi->SR & SPI_SR_TXE));
	spi->DR = data;
	while (!(spi->SR & SPI_SR_RXNE));
	return (uint8_t)spi->DR;
}

void SPI_GPIO_ResetSS(SPI_PINOUT* pinout){
	GPIO_ResetPin((GPIO_TypeDef*)pinout->ss.port, pinout->ss.pin);
}

void SPI_GPIO_SetSS(SPI_PINOUT* pinout){
	GPIO_SetPin((GPIO_TypeDef*)pinout->ss.port, pinout->ss.pin);
}

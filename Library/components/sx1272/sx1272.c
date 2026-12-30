#include "gpio.h"
#include "sx1272.h"

/* Trame SPI du SX1272 : 1er octet = bit wnr (7) + adresse (6-0), 2e octet = donnée */
#define SX1272_SPI_WRITE    0x80    // wnr = 1 : écriture
#define SX1272_SPI_READ     0x7F    // wnr = 0 : lecture

void SX1272_Write_Reg(uint8_t regAddr, uint8_t regData){
	SPI1_ResetSS();
	SPI1_TransmitReceive(regAddr | SX1272_SPI_WRITE);   // adresse + bit d'écriture
	SPI1_TransmitReceive(regData);                      // donnée
	SPI1_SetSS();
}

uint8_t SX1272_ReadReg(uint8_t regAddr){
	SPI1_ResetSS();
	SPI1_TransmitReceive(regAddr & SX1272_SPI_READ);    // adresse, réponse ignorée
	uint8_t value = SPI1_TransmitReceive(0x00);         // octet factice : renvoie le contenu
	SPI1_SetSS();

	return value;
}

/* ---------- Fréquence en kHz (860000 à 1020000) ---------- */

void SX1272_SetFreq(uint32_t freq_kHz){
	uint32_t frf = ((uint64_t)freq_kHz * 16384) / 1000;   // Frf = F / 61,035 Hz = F(kHz) x 16,384

	SX1272_Write_Reg(0x06, (frf >> 16) & 0xFF);         // RegFrfMsb
	SX1272_Write_Reg(0x07, (frf >> 8)  & 0xFF);         // RegFrfMid
	SX1272_Write_Reg(0x08,  frf        & 0xFF);         // RegFrfLsb
}

/* ---------- Spreading Factor (7 à 12) ---------- */

void SX1272_SetSF(uint8_t sf){
	SX1272_Write_Reg(0x1E, (sf << 4) | 0x04);           // RegModemConfig2 : SF (bits 7-4) + AGC auto
	SX1272_Write_Reg(0x1D, (sf >= 11) ? 0x09 : 0x08);   // RegModemConfig1 : BW 125, CR 4/5 (+ LDRO en SF11/12)
}

/* ---------- Init : LoRa, 868,1 MHz ---------- */

void SX1272_Init(void){
	SX1272_Write_Reg(0x01, 0x00);               // RegOpMode : sleep
	SX1272_Write_Reg(0x01, 0x80);               // RegOpMode : sleep + LoRa
	SX1272_Write_Reg(0x01, 0x81);               // RegOpMode : standby + LoRa

	SX1272_SetFreq(868100);
}

/* ---------- Emission d'une trame ---------- */

void SX1272_Send(uint8_t* data, uint8_t len){
	SX1272_Write_Reg(0x0D, 0x80);               // RegFifoAddrPtr = début zone TX (0x80)
	for (uint8_t i = 0; i < len; i++) {
		SX1272_Write_Reg(0x00, data[i]);        // RegFifo : le pointeur avance tout seul
	}
	SX1272_Write_Reg(0x22, len);                // RegPayloadLength
	SX1272_Write_Reg(0x12, 0xFF);               // RegIrqFlags : effacer les drapeaux

	GPIO_SetPin(GPIOC, 1);                      // antenne -> TX
	SX1272_Write_Reg(0x01, 0x83);               // RegOpMode : TX + LoRa -> c'est parti

	while ((SX1272_ReadReg(0x12) & 0x08) == 0); // attendre TxDone (bit 3 de RegIrqFlags)

	SX1272_Write_Reg(0x12, 0x08);               // effacer TxDone
	GPIO_ResetPin(GPIOC, 1);                    // antenne -> RX
}

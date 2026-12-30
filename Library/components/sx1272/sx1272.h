#ifndef SX1272_SX1272_H_
#define SX1272_SX1272_H_

#include <stdint.h>
#include "spi.h"

/* ===== Registres du SX1272 ===== */
#define SX1272_REG_LNA       0x0C    // gain LNA (bits 7-5) + LnaBoost (bits 1-0)
#define SX1272_REG_VERSION   0x42    // lecture seule
#define SX1272_VERSION       0x22    // valeur attendue pour un SX1272

void    SX1272_Write_Reg(uint8_t regAddr, uint8_t regData);
uint8_t SX1272_ReadReg(uint8_t regAddr);


void    SX1272_SetFreq(uint32_t freq_kHz);
void    SX1272_SetSF(uint8_t sf);
void    SX1272_Init(void);
void    SX1272_Send(uint8_t* data, uint8_t len);

#endif /* SX1272_SX1272_H_ */

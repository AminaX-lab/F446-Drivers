#ifndef _MYTEST_H__
#define _MYTEST_H__


#include <stdint.h>
#include <stm32f446xx.h>
#include <stdio.h>
#include "onewire.h"
#include "ds18b20.h"

void TEST_OneWire_Reset(ONEWIRE_PINOUT* onewire_pinout);
void TEST_OneWire_WritingByte(ONEWIRE_PINOUT* onewire_pinout, uint8_t data);

void TEST_OneWire_DetectPresence(ONEWIRE_PINOUT* onewire_pinout);


void TEST_DS18B20_Temperature(ONEWIRE_PINOUT* onewire_pinout);



#endif

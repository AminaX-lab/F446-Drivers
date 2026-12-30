#include "ds18b20.h"

float DS18B20_GetTemperature(ONEWIRE_PINOUT *oneWire_pinout) {
	uint8_t lsb = 0;
	uint8_t msb = 0;
	int16_t raw = 0;

	if (ONEWIRE_Reset(oneWire_pinout) != 0) {
		printf("[DS18B20] Pas de capteur\r\n");
		return -1000.0;
	}
	ONEWIRE_WriteByte(oneWire_pinout, 0xCC);
	ONEWIRE_WriteByte(oneWire_pinout, 0x44);

	SYSTICK_Delay(750);

	ONEWIRE_Reset(oneWire_pinout);
	ONEWIRE_WriteByte(oneWire_pinout, 0xCC);
	ONEWIRE_WriteByte(oneWire_pinout, 0xBE);

	lsb = ONEWIRE_ReadByte(oneWire_pinout);
	msb = ONEWIRE_ReadByte(oneWire_pinout);

	printf("[DS18B20] lsb = 0x%02X  msb = 0x%02X\r\n", lsb, msb);

	raw = (int16_t)((msb << 8) | lsb);

	return (float)raw / 16.0;

}

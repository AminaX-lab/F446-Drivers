#include "ds18b20_port.h"
#include "timer.h"

void DS18B20_DELAY_Ms(uint32_t ms){
	SYSTICK_Delay(ms);
}

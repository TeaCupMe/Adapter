#define SOURCE_USES_ADAPTER
#include "Adapter/System.h"

#ifdef ARDUINO
#include "Arduino.h"

uint32_t interfaces::system::GetTick() {
	return millis();
}

void interfaces::system::Delay(uint32_t milliseconds) {
	delay(milliseconds);
}

#endif /* ARDUINO */



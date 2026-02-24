#define SOURCE_USES_ADAPTER
#include "Adapter/GPIO.h"
#if defined(ARDUINO)

interfaces::GPIO::GPIO(GPIO_HANDLE_TYPE pin): _pin(pin) { }

uint8_t interfaces::GPIO::read() const
{ return digitalRead(_pin); }

void interfaces::GPIO::write(uint8_t state) const
{ digitalWrite(_pin, state > 0 ? HIGH : LOW); }

bool interfaces::GPIO::isValid() const 
{ return _pin != 0; }


#endif /* defined(HAL_GPIO_MODULE_ENABLED) && !defined(ARDUINO) */

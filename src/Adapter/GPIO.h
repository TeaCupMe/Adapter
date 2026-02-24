#ifndef ADAPTER_GPIO_H_
#define ADAPTER_GPIO_H_

#include "Adapter_def.h"

#ifdef ARDUINO
/*********************************/
/********** Arduino IDE **********/
/*********************************/
	#include "Arduino.h"
	#define ADAPTER_GPIO_ENABLED
	namespace interfaces {using GPIO_HANDLE_TYPE = uint8_t;}

#else
/*********************************/
/************ Native *************/
/*********************************/
	#if defined(AVR)
	/************** AVR  **************/
		//  This is not yet supported, but it is here for future reference.
		//  AVR-series outside Arduino IDE
		#error "Bare AVR outside of Arduino IDE is not yet supported"

	#elif defined(USE_HAL_DRIVER) // TODO Change to more reusable symbol
	/************  STM32 **************/

		// Include HAL for supported STM32 platforms
		#include "./STM32/stm32xxyy_hal.h"

		#ifndef HAL_MODULE_ENABLED
			#error "HAL configuration incorrect"
		#endif

		#ifdef HAL_GPIO_MODULE_ENABLED
			// define STM32-specific handle type for GPIO
			#define ADAPTER_GPIO_ENABLED
			namespace interfaces {
				using GPIO_HANDLE_TYPE = struct {
					GPIO_TypeDef* port = nullptr;
					uint16_t pin = 0;
				};

			}

		#elif !defined(SOURCE_USES_ADAPTER)
			#error "GPIO not enabled as part of HAL"
		#endif


	// #elif defined(AMUR)
	/************** AMUR *************/
		// #error "AMUR not yet supported"

	#else
	/************ UNKNOWN ************/
		#ifndef SOURCE_USES_ADAPTER
			#error Unsupported system: neither AVR/ARDUINO nor USE_HAL_DRIVER defined. Please check your platform macros.  \
			 		Currently supported systems are: stm32 with HAL, stm32duino. AVR planned for future support.
		#endif
	#endif
#endif /* ARDUINO */


#ifdef ADAPTER_GPIO_ENABLED
#include "Adapter/System.h"

namespace interfaces {

class GPIO final {
private:
	GPIO_HANDLE_TYPE _pin;
public:
	GPIO(GPIO_HANDLE_TYPE port);
	GPIO() {}

	uint8_t read() const;

	void write(uint8_t state) const;

	void reset() const { write(0); }
	void set() const { write(1); }

	ADAPTER_RETURN_STATUS_TYPE wait(uint8_t state, uint16_t timeout = 0xFFFF) const {
		using system::GetTick;
		state = !!state; // To convert any uint to 0 or 1
		uint32_t startTime = GetTick();
		while(read() != state)
		{
			if ((GetTick() - startTime) > timeout) { return (ADAPTER_RETURN_STATUS_TYPE) Adapter_StatusTypeDef::ADAPTER_TIMEOUT; }
		}
		return (ADAPTER_RETURN_STATUS_TYPE) Adapter_StatusTypeDef::ADAPTER_OK;
	};

	uint8_t waitReset(uint16_t timeout = 0xFFFF) const { return wait(0, timeout); }
	uint8_t waitSet(uint16_t timeout = 0xFFFF) const { return wait(1, timeout); }
	bool isValid() const;
};

} /* namespace intefaces */

#endif /* ISL_GPIO_ENABLED */
#endif /* ADAPTER_GPIO_H_ */

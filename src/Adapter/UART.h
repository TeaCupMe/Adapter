#ifndef ADAPTER_UART_H_
#define ADAPTER_UART_H_

#include "Adapter_def.h"

#ifdef ARDUINO
/*********************************/
/********** Arduino IDE **********/
/*********************************/
	#include "Arduino.h"
	#include <HardwareSerial.h>
	#define	ADAPTER_UART_ENABLED
	namespace interfaces {using UART_HANDLE_TYPE = HardwareSerial;}

#else
/*********************************/
/************ Native *************/
/*********************************/
	// Resolve platform-dependent UART
	#if defined(AVR)
	/************** AVR  **************/
		//  This is not yet supported, but it is here for future reference.
		//  AVR-series outside Arduino IDE
		#error "Bare AVR outside of Arduino IDE is not yet supported"

	#elif defined(USE_HAL_DRIVER)
	/*****  STM32 and stm32duino ******/

		// Include hal for supported STM32 platforms
		#include "./STM32/stm32xxyy_hal.h"

		#ifndef HAL_MODULE_ENABLED
			#error "HAL configuration incorrect"
		#endif

		#ifdef HAL_UART_MODULE_ENABLED
			// define STM32-specific handle type for UART
			#define	ADAPTER_UART_ENABLED
			namespace interfaces {using UART_HANDLE_TYPE = UART_HandleTypeDef;}
		#elif !defined(SOURCE_USES_ADAPTER)
			#error "UART not enabled as part of HAL"
		#endif

	/************** AMUR *************/
	// #elif defined(AMUR)
		// #error "AMUR not yet supported"
	/************ UNKNOWN ************/
	#else
		#ifndef SOURCE_USES_ADAPTER
			#error Unsupported system: neither AVR/ARDUINO nor USE_HAL_DRIVER defined. Please check your platform macros.  \
			 		Currently supported systems are: stm32 with HAL, stm32duino. AVR planned for future support.
		#endif
	#endif
#endif

#ifdef ADAPTER_UART_ENABLED

#include "Adapter/System.h"


#define ASSERT_UART_HAVE() \
if(!_huart) { \
logText("No uart handle"); \
return Adapter_StatusTypeDef::ADAPTER_ERROR; \
}

#ifdef LOGDATA
	#define LOG_UART_BUFFER(Sep, Data, Nbytes) { \
		logText(" - "); \
		for(uint8_t i = 0; i < Nbytes; i++) { \
		logHEX(Data[i]); \
		if (i != (Nbytes - 1)) logText(Sep); \
		} \
		}
#else
	#define LOG_UART_BUFFER(Sep, Data, Nbytes)
#endif

namespace interfaces {

class UART final {
	UART_HANDLE_TYPE *_huart = 0;
public:
 	UART(UART_HANDLE_TYPE *huart): _huart(huart) { };
	UART(UART_HANDLE_TYPE &huart): _huart(&huart) { };

	uint8_t available();
	ADAPTER_RETURN_STATUS_TYPE receive(uint8_t* rx_buf, uint16_t count, uint16_t timeout = 1000);
	ADAPTER_RETURN_STATUS_TYPE transmit(uint8_t* tx_buf, uint16_t count, uint16_t timeout = 1000);
	ADAPTER_RETURN_STATUS_TYPE transmitAsync(uint8_t* tx_buf, uint16_t count);

	// В Arduino API есть аналоги - find() и findUntil(). Делают похожую вещь, маловероятно, что сильно оптимальнее. 
	// https://docs.arduino.cc/language-reference/en/functions/communication/serial/find/
	ADAPTER_RETURN_STATUS_TYPE waitFor (const uint8_t symbol, uint16_t timeout = 0xFFFF) {
		uint32_t nowTime = system::GetTick();
		uint32_t finishTime = nowTime + timeout;

		uint8_t temp;
		
		Adapter_StatusTypeDef status = ADAPTER_OK;

		while (nowTime < finishTime) {
			status = receive(&temp, 1, finishTime - nowTime);
			if (status != ADAPTER_OK) return (ADAPTER_RETURN_STATUS_TYPE) status;
			
			if (temp == symbol) {
				return (ADAPTER_RETURN_STATUS_TYPE) ADAPTER_OK;
			}
			nowTime = system::GetTick();
		}
		return (ADAPTER_RETURN_STATUS_TYPE) ADAPTER_TIMEOUT;

	}

	ADAPTER_RETURN_STATUS_TYPE waitForPattern(uint8_t* pattern, uint8_t patternLength, uint16_t timeout = 0xFFFF) {
		uint32_t nowTime = system::GetTick();
		uint32_t finishTime = nowTime + timeout;
		uint8_t* tempBuf = new uint8_t[patternLength];
		uint8_t matched = 0;
		
		Adapter_StatusTypeDef status = ADAPTER_OK;

		while (matched < patternLength) {
			nowTime = system::GetTick();
			// if (nowTime > finishTime) return ADAPTER_TIMEOUT; // Вроде необязательно тут...

			status = receive(tempBuf + matched, 1, finishTime - system::GetTick());
			
			if (status != ADAPTER_OK) return (ADAPTER_RETURN_STATUS_TYPE) status;
			
			if (tempBuf[matched] == pattern[matched])
				matched++;
			else 
				matched = 0;
		}
		return (ADAPTER_RETURN_STATUS_TYPE) status;
	}
};

} /* namespace intefaces */

#endif /* ISL_UART_ENABLED */

#endif /* ADAPTER_UART_H_ */

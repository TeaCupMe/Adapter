#define SOURCE_USES_ADAPTER
#include "Adapter/UART.h"

#if defined(HAL_UART_MODULE_ENABLED) && !defined(ARDUINO) // If HAL SPI is enabled and no Arduino framework

uint8_t interfaces::UART::available() {
    return __HAL_UART_GET_FLAG(_huart, UART_FLAG_RXNE); // TODO implement for HAL??
}

ADAPTER_RETURN_STATUS_TYPE interfaces::UART::receive(uint8_t* rx_buf, uint16_t count, uint16_t timeout) {
	return (ADAPTER_RETURN_STATUS_TYPE) HAL_UART_Receive(_huart, rx_buf, count, timeout);
}

ADAPTER_RETURN_STATUS_TYPE interfaces::UART::transmit(uint8_t* tx_buf, uint16_t count, uint16_t timeout) {
    return (ADAPTER_RETURN_STATUS_TYPE) HAL_UART_Transmit(_huart, tx_buf, count, timeout);
}

ADAPTER_RETURN_STATUS_TYPE interfaces::UART::transmitAsync(uint8_t* tx_buf, uint16_t count) {
    return (ADAPTER_RETURN_STATUS_TYPE) HAL_UART_Transmit_IT(_huart, tx_buf, count);
}

#endif /* defined(HAL_UART_MODULE_ENABLED) && !defined(ARDUINO) */

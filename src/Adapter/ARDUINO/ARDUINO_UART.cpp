#define SOURCE_USES_ADAPTER
#include "Adapter/UART.h"

#if defined(ARDUINO) // If HAL SPI is enabled and no Arduino framework

uint8_t interfaces::UART::available() {
    return _huart->available(); // TODO implement for HAL??
}

ADAPTER_RETURN_STATUS_TYPE interfaces::UART::receive(uint8_t* rx_buf, uint16_t count, uint16_t timeout) {
    // uint32_t finishTime = system::GetTick() + timeout;

    // while (finishTime < system::GetTick()) {
    //     if (available() >= count) {
    //         if (_huart->readBytes(rx_buf, count) == count) {
    //             return ISL_OK;
    //         } else {
    //             return ISL_ERROR;
    //         }
    //     }
    // }
    // return ISL_TIMEOUT;
    
    // Алтернативно - тут мы пишем в пользовательский буффер даже если принято недостаточно данных, выглядит не очень
    _huart->setTimeout(timeout);
	return (ADAPTER_RETURN_STATUS_TYPE) (_huart->readBytes(rx_buf, count) == count ? Adapter_StatusTypeDef::ADAPTER_OK : Adapter_StatusTypeDef::ADAPTER_TIMEOUT);
}

ADAPTER_RETURN_STATUS_TYPE interfaces::UART::transmit(uint8_t* tx_buf, uint16_t count, uint16_t timeout) {
    Adapter_StatusTypeDef status = _huart->write(tx_buf, count) == count ? Adapter_StatusTypeDef::ADAPTER_OK : Adapter_StatusTypeDef::ADAPTER_ERROR;
    while (_huart->availableForWrite() < SERIAL_TX_BUFFER_SIZE - 1);
    return (ADAPTER_RETURN_STATUS_TYPE) status;
}

ADAPTER_RETURN_STATUS_TYPE interfaces::UART::transmitAsync(uint8_t* tx_buf, uint16_t count) {
    if (_huart->availableForWrite() < count) return Adapter_StatusTypeDef::ADAPTER_BUSY;
    return (ADAPTER_RETURN_STATUS_TYPE) ((_huart->write(tx_buf, count) == count ? Adapter_StatusTypeDef::ADAPTER_OK : Adapter_StatusTypeDef::ADAPTER_ERROR));
}

#endif /* defined(HAL_UART_MODULE_ENABLED) && !defined(ARDUINO) */
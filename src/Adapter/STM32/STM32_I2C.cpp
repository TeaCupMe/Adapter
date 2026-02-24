
#define SOURCE_USES_ADAPTER
#include "Adapter/I2C.h"

#if defined(HAL_I2C_MODULE_ENABLED) && !defined(ARDUINO)

#include <Adapter/STM32/STM32_I2C_Err.h>

interfaces::I2C::I2C(I2C_HANDLE_TYPE *hi2c): _hi2c(hi2c)
{
}

interfaces::I2C::I2C(I2C_HANDLE_TYPE *hi2c, I2CSpeed speed): _hi2c(hi2c), _speed(speed)
{
}



Adapter_StatusTypeDef interfaces::I2C::innerIsReady(uint8_t deviceAddress)
{
	LOG_I2C_ADDRESS();
	logText(": ");
	Adapter_StatusTypeDef status = logStatus(
			(Adapter_StatusTypeDef) HAL_I2C_IsDeviceReady(_hi2c, deviceAddress << 1, 1, 1000)
	);
	logText("\n");
	return status;
}


ADAPTER_RETURN_STATUS_TYPE interfaces::I2C::read(uint8_t deviceAddress, uint8_t* data, uint8_t nBytes)
{
	ASSERT_I2C_HAVE();
	LOG_I2C_ADDRESS();
	logText(" read ");
	logNumber(nBytes);
	logText("bytes > ");

	Adapter_StatusTypeDef status = logStatus(
			(Adapter_StatusTypeDef) HAL_I2C_Master_Receive(_hi2c, deviceAddress << 1, data, nBytes, 1000)
	);
	if (status == Adapter_StatusTypeDef::ADAPTER_OK) { LOG_I2C_BUFFER(", ", data, nBytes); }
	else {I2C_ErrorAnalyzer(_hi2c);}

	logText("\n");
	return (ADAPTER_RETURN_STATUS_TYPE) status;

}

ADAPTER_RETURN_STATUS_TYPE interfaces::I2C::readMem(uint8_t deviceAddress, uint8_t reg, uint8_t* data, uint8_t nBytes)
{
	ASSERT_I2C_HAVE();
	LOG_I2C_ADDRESS();
	logText(" read from memory ");
	logHEX(reg);
	logText(" ");
	logNumber(nBytes);
	logText("bytes > ");
	Adapter_StatusTypeDef status = logStatus(
			(Adapter_StatusTypeDef) HAL_I2C_Mem_Read(
			_hi2c,
			deviceAddress << 1,
			reg,
			I2C_MEMADD_SIZE_8BIT,
			data,
			nBytes,
			1000
		)
	);

	if (status == Adapter_StatusTypeDef::ADAPTER_OK) { LOG_I2C_BUFFER(", ", data, nBytes); }
	else {I2C_ErrorAnalyzer(_hi2c);}

	logText("\n");
	return (ADAPTER_RETURN_STATUS_TYPE) status;
}

ADAPTER_RETURN_STATUS_TYPE interfaces::I2C::write(uint8_t deviceAddress, uint8_t* data, uint8_t nBytes)
{
	ASSERT_I2C_HAVE();
	LOG_I2C_ADDRESS();
	logText(" write ");
	logNumber(nBytes);
	logText(" bytes ");
	LOG_I2C_BUFFER(", ", data, nBytes);
	logText(" > ");
	Adapter_StatusTypeDef status = logStatus(
			(Adapter_StatusTypeDef) HAL_I2C_Master_Transmit(_hi2c, deviceAddress << 1, data, nBytes, 1000)
	);

	if (status == Adapter_StatusTypeDef::ADAPTER_OK) { LOG_I2C_BUFFER(", ", data, nBytes); }
	else {I2C_ErrorAnalyzer(_hi2c);}

	logText("\n");
	return (ADAPTER_RETURN_STATUS_TYPE) status;
}

ADAPTER_RETURN_STATUS_TYPE interfaces::I2C::writeMem(uint8_t deviceAddress, uint8_t reg, uint8_t* data, uint8_t nBytes)
{
	ASSERT_I2C_HAVE();
	LOG_I2C_ADDRESS();
	logText(" write from memory ");
	logHEX(reg);
	logText(" ");
	logNumber(nBytes);
	logText(" bytes ");
	LOG_I2C_BUFFER(", ", data, nBytes);
	logText(" > ");
	Adapter_StatusTypeDef status = logStatus(
			(Adapter_StatusTypeDef) HAL_I2C_Mem_Write(
				_hi2c,
				deviceAddress << 1,
				reg,
				I2C_MEMADD_SIZE_8BIT,
				data,
				nBytes,
				1000)
	);
	if (status == Adapter_StatusTypeDef::ADAPTER_OK) { LOG_I2C_BUFFER(", ", data, nBytes); }
	else {I2C_ErrorAnalyzer(_hi2c);}

	logText("\n");
	return (ADAPTER_RETURN_STATUS_TYPE) status;
}

interfaces::I2C::~I2C()
{
}

#endif /* HAL_I2C_MODULE_ENABLED */

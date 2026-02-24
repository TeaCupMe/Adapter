#ifndef ADAPTER_DEF_H_
#define ADAPTER_DEF_H_

#ifndef ADAPTER_RETURN_STATUS_TYPE 
#define ADAPTER_RETURN_STATUS_TYPE Adapter_StatusTypeDef
#endif

enum Adapter_StatusTypeDef {
	ADAPTER_OK      = 0x00U,
	ADAPTER_ERROR	= 0x01U,
	ADAPTER_BUSY	= 0x02U,
	ADAPTER_TIMEOUT	= 0x03U
};

#if !defined(LOG)
#define logText(text);
#define logHEX(val);
#define logNumber(val);
#define logStatus(status) status;
#endif

#endif /* ADAPTER_DEF_H_ */
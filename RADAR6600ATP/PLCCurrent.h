#pragma once

#include <afxwin.h>

#include "CSP.h"
#include "Global.h"




// --- using it 
#define REQ_RESET_LOW L"REQ_RESET_LOW"
#define REQ_RESET_LOW_OK L"RES_RESET_LOW_OK"
#define REQ_RESET_HIGH L"REQ_RESET_HIGH"
#define REQ_RESET_HIGH_OK L"RES_RESET_HIGH_OK"
#define REQ_BOOT_HIGH L"REQ_BOOT_HIGH"
#define REQ_BOOT_HIGH_OK L"RES_BOOT_HIGH_OK"
#define REQ_BOOT_LOW L"REQ_BOOT_LOW"
#define REQ_BOOT_LOW_OK L"RES_BOOT_LOW_OK"
#define REQ_ECU_ON L"REQ_ECU_ON"
#define REQ_ECU_ON_OK L"RES_ECU_ON_OK"
#define REQ_ECU_OFF L"REQ_ECU_OFF"
#define REQ_ECU_OFF_OK L"RES_ECU_OFF_OK"
// --end of it. 










#define REQ_JIG_ON L"REQ_JIG_ON"
#define REQ_JIG_ON_OK L"RES_JIG_ON_OK"
#define REQ_JIG_OFF L"REQ_JIG_OFF"
#define REQ_JIG_OFF_OK L"RES_JIG_OFF_OK"
#define REQ_RESET L"REQ_RESET"
#define REQ_RESET_OK L"RES_RESET_OK"
#define REQ_BOOT_ON L"REQ_BOOT_ON"
#define REQ_BOOT_ON_OK L"RES_BOOT_ON_OK"
#define REQ_BOOT_OFF L"REQ_BOOT_OFF"
#define REQ_BOOT_OFF_OK L"RES_BOOT_OFF_OK"

// end it .   




#define REQ_RESET_MODE L"REQ_RESET_MODE"
#define REQ_BOOT_MODE L"REQ_BOOT_MODE"
#define REQ_BOOT_MODE_OK L"RES_BOOT_MODE_OK"
#define REQ_READ_VOLTAGE L"REQ_READ_VOLTAGE"
#define REQ_READ_VOLTAGE_OK L"RES_READ_VOLTAGE_OK"

#define REQ_STOP_READING L"REQ_STOP_READING"
#define REQ_STOP_READING_OK L"REQ_STOP_READING_OK"

#define REQ_ESP_INIT_MODE L"REQ_ESP_INIT"
#define REQ_ESP_INIT_OK L"RES_ESP_INIT_OK"
#define FACTORY_PLC_CMD_DARK_ON L"REQ_DARK_ON"
#define FACTORY_PLC_CMD_DARK_ON_OK L"RES_DARK_ON_OK"
#define FACTORY_PLC_CMD_IGN_ON L"REQ_IGN_ON"
#define FACTORY_PLC_CMD_IGN_ON_OK L"RES_IGN_ON_OK"
#define FACTORY_PLC_CMD_B_ON L"REQ_B_ON"
#define FACTORY_PLC_CMD_B_ON_OK L"RES_B_ON_OK"
#define FACTORY_PLC_CMD_MA_SWITCH L"REQ_MA_SWITCH"
#define FACTORY_PLC_CMD_MA_SWITCH_OK L"RES_MA_SWITCH_OK"
#define FACTORY_PLC_CMD_GPIOA_HI L"REQ_A_HI"
#define FACTORY_PLC_CMD_GPIOA_HI_OK L"RES_A_HI_OK"
#define FACTORY_PLC_CMD_GPIOA_LO L"REQ_A_LO"
#define FACTORY_PLC_CMD_GPIOA_LO_OK L"RES_A_LO_OK"
#define FACTORY_PLC_CMD_GET_GPIOB L"REQ_GET_B"
#define FACTORY_PLC_CMD_GET_GPIOB_HI L"RES_GET_B_HI"
#define FACTORY_PLC_CMD_GET_GPIOB_LO L"RES_GET_B_LO"
#define FACTORY_PLC_CMD_GPIOC_HI L"REQ_C_HI"
#define FACTORY_PLC_CMD_GPIOC_HI_OK L"RES_C_HI_OK"
#define FACTORY_PLC_CMD_GPIOC_LO L"REQ_C_LO"
#define FACTORY_PLC_CMD_GPIOC_LO_OK L"RES_C_LO_OK"
#define FACTORY_PLC_CMD_GET_ACTIVE L"REQ_ACTIVE"
#define REQ_FINISH_VOLTAGE L"REQ_FINISH_VOLTAGE"
#define REQ_FINISH_VOLTAGE_OK L"RES_FINISH_VOLTAGE_OK"
#define REQ_RESET_INA226 L"REQ_RESET_INA226"
#define REQ_RESET_INA226_OK L"RES_RESET_INA226_OK"
#define REQ_RESET_ESP32 L"REQ_RESET_ESP32"
#define REQ_RESET_ESP32_OK L"RES_RESET_ESP32_OK"
#define REQ_WATCHDOG_RESET L"REQ_WATCHDOG_RESET"
#define REQ_WATCHDOG_RESET_OK L"RES_WATCHDOG_RESET_OK"
//GPIO relay command
#define FACTORY_PLC_CMD_LI_ON L"REQ_LI_ON\r\n"
#define FACTORY_PLC_CMD_LI_ON_OK L"RES_LI_ON"
#define FACTORY_PLC_CMD_LI_OFF L"REQ_LI_OFF\r\n"
#define FACTORY_PLC_CMD_LI_OFF_OK L"RES_LI_OFF"
#define FACTORY_PLC_CMD_RI_ON L"REQ_RI_ON\r\n"
#define FACTORY_PLC_CMD_RI_ON_OK L"RES_RI_ON"
#define FACTORY_PLC_CMD_RI_OFF L"REQ_RI_OFF\r\n"
#define FACTORY_PLC_CMD_RI_OFF_OK L"RES_RI_OFF"
#define FACTORY_PLC_CMD_PS_ON L"REQ_PS_ON\r\n"
#define FACTORY_PLC_CMD_PS_ON_OK L"RES_PS_ON"
#define FACTORY_PLC_CMD_PS_OFF L"REQ_PS_OFF\r\n"
#define FACTORY_PLC_CMD_PS_OFF_OK L"RES_PS_OFF"
#define FACTORY_PLC_CMD_BootON L"REQ_BootON"
#define FACTORY_PLC_CMD_BootON_OK L"RES_BootON_OK"
#define FACTORY_PLC_CMD_BootON_NG L"RES_BootON_NG"
#define FACTORY_PLC_CMD_BootOFF L"REQ_BootOFF"
#define FACTORY_PLC_CMD_BootOFF_OK L"RES_BootOFF_OK"
#define FACTORY_PLC_CMD_BootOFF_NG L"RES_BootOFF_NG"

#define PLC_BAUDRATE 9600


#define PLC_RETRY_TIMES 3
class RadarATPTestDlg;
// PLCCurrent
class PLCCurrent : public CWnd
{
	DECLARE_DYNAMIC(PLCCurrent)

public:

	PLCCurrent& operator=(const PLCCurrent& PLCCurrent)
	{
		this->index = PLCCurrent.index;
		return *this;
	}
	PLCCurrent();
	virtual ~PLCCurrent();
	void SetRadarATPTestDlgPtr(RadarATPTestDlg* RadarTestDlg);
	void WriteLogFile(const CString& strLogMessage);
	BOOL Init(int nCOMport = 1);
	BOOL Exit();
	//BOOL ReqPowerON(CString strCurrentCmd);
	BOOL ArduinoCmd(CString sCmd, CString sResponse);
	BOOL ArduinoCmd(const CString sCmd, const CString sResponse, CString& value, int readtimeout, int sendTimeout);
	//BOOL ArduinoCmd(const CString sCmd, const CString sResponse, CString& value, int readtimeout, int sendTimeout);
	BOOL ArduinoCmd(const CString sCmd, const CString sResponse, CString& value);
	BOOL RequestBootMode(const CString sCmd, const CString sResponse);

	//BOOL ReqDarkON(CString strCurrentCmd);
	BOOL ReqBON(CString strCurrentCmd);
	BOOL ReqIGNON(CString strCurrentCmd);
	//BOOL ReqSwitchMA(CString strCurrentCmd);
	//BOOL ReqPowerOFF(CString strCurrentCmd);
	BOOL SendCmdDataToPLC(CString strCmd);
	BOOL ReadDataFromPLC(CString& strData,int nRepeat=3);
	//BOOL ReqGpioStatus(CString strSendCmd, CString strRcvCmd);
	//BOOL ReqCurrentValue(CString strCurrentCmd, CString& getValue);
	//BYTE reg_value[GDM_DATA_LEN];
	CSP m_COMPort;
	BYTE m_bBuffer[PARSE_BUF_SIZE];
	int index;
protected:
	DECLARE_MESSAGE_MAP()
private:
	RadarATPTestDlg* m_pRadarATPTestDlg2{ nullptr };
};



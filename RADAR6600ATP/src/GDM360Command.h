#pragma once

#include <afxwin.h>

#include "CSP.h"
// GDM360Command
#define GDM_RCV_DATA_LEN  20
#define GDM_PAS_DATA_LEN  7
#define INIT_VOL_CURRENT_VALUE     99999
#define GDM_BAUDRATE 2400
#define ACTIVE_CURRENT_METER	1
#define DARK_CURRENT_METER		2

class GDM360Command : public CWnd
{
	DECLARE_DYNAMIC(GDM360Command)

public:
	GDM360Command();
	virtual ~GDM360Command();

	//CAcComPort  g_ComPort;
	BOOL Init(int nCOMport = 1);
	BOOL Exit();
	BOOL ReadComPort(double& dCurrentValue);
	BOOL GetVoltage(double& dTotalVoltage,int ntimes);
	BOOL WriteLogEX(CString strState,CString strCommend);
	inline void SetRoughRange(double dMin, double dMax){dMinValue=dMin; dMaxValue=dMax;}
	inline void SetMeterNum(int n){m_nMeter=n;}
	inline int GetMeterNum(){return m_nMeter;}
	CString m_strLog;
	int m_nMeter;
protected:
	CSP m_COMPort;
	double dMinValue;
	double dMaxValue;
	DECLARE_MESSAGE_MAP()
};



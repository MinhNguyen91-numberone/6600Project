#pragma once
#include <afx.h>
#include <afxmt.h>

#include <string>

#include "CSP.h"
#include "PC2MCUDef.h"
//#include "RadarATPTestDlg.h"

class RadarATPTestDlg;
//Minh added. the class is based class for communication between PC and MCU via serial port 

class SerialMCUCommunicatorCSP
{
private:
	CSP m_COMPort;
	CString m_strValue;
	RadarATPTestDlg* m_pRadarAtpTestDlg{ nullptr };
public:
	SerialMCUCommunicatorCSP();
    ~SerialMCUCommunicatorCSP();
	BOOL Init(int nCOMport=1);
	void Exit();
	virtual  bool SendCmdDataToSOC(CString strCmd);
	virtual BOOL ReadDataFromSOC(CString& strData, int nReadCnt = PARSE_BUF_SIZE, int nRepeat = 5);
	virtual bool CommandToBoard(CString& strID, const CString& command, const CString& response, const int &sentTimeOut, const int &recieveTimeOut, const int &retryTime);
	bool GetResponseChecksum(CString str, CString& strResponse);
	int  CalcChecksum(CString& strBuffer) const;
	void SetRadarATPTestDlgPtr(RadarATPTestDlg* RadarTestDlg);
	void WriteLogFile(const CString& strLogMessage);
	// need to write log to a file. 
public:
	/*int nSVnum;
	int nResponseTest;
	int index;
	BOOL m_bExitRxThread;*/
	int index;
	BYTE m_bBuffer[PARSE_BUF_SIZE], m_bBuffer_Half[PARSE_BUF_SIZE];
};

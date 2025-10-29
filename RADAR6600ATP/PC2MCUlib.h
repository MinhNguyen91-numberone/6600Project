#pragma once

#include <afx.h>
#include <afxmt.h>

#include <string>

#include "CSP.h"
#include "PC2MCUDef.h"
#include <vector>

class RadarATPTestDlg;

// PC2MCUlib

class PC2MCUlib
{
public:
	// Assignment Operator
	PC2MCUlib& operator=(const PC2MCUlib& PC2MCUlib) {
		this->nSVnum = PC2MCUlib.nSVnum;
		this->nResponseTest = PC2MCUlib.nResponseTest;
		this->m_bExitRxThread = PC2MCUlib.m_bExitRxThread;
		//*this->m_VTimeItem = *PC2MCUlib.m_VTimeItem;
		this->index = PC2MCUlib.index;
		return *this;
	}

	PC2MCUlib();
	virtual ~PC2MCUlib();
	BOOL CStringToDoubleVector(const CString& inputString, std::vector<double>& result);
	std::vector<CString> extractSubstrings(const CString& input, const CString& startString);
	void SetRadarATPTestDlgPtr(RadarATPTestDlg *RadarTestDlg);
	void WriteLogFile(const CString& strLogMessage);
	void WriteBufferToFile(char *szBuffer, const size_t nBufferSize);

	BOOL Init(int nCOMport);
	void Exit();

	inline int CalcChecksum(const std::wstring& buffer) const;
	inline int CalcChecksum(CString& strBuffer) const;
	BOOL ResetSystem(void);
	BOOL SuspendSystem(void);
	BOOL EnterCmdMode(void);
	BOOL SendCmd(CString strcmd, DWORD waitcmd);
	BOOL SendCmdRetry(CString strcmd, DWORD waitcmd, int retrytimes = TEST_TIMES);
	BOOL GetResponseChecksum(CString str, CString & strResponse);
	BOOL WriteRADARSN(CString& strID, int slen);
	BOOL ReadRADARSN(CString& strID, int slen);
	BOOL SendRadarPowerCtrlCmd(CString strCmd);
	BOOL GetCPUVer(CString strVerCmd, CString& strVer);
	//BOOL GetIndicatorVer(CString strVerCmd, CString& strVer);
	//BOOL GetBuzzerMode(CString strVerCmd, CString& strVer);
	BOOL GetLedTestPattern(CString strCmd, CString& strVer);

	BOOL GetRADARSN(CString strVerCmd, CString& strSN);
	BOOL CheckATPMode(void);
	BOOL CheckCANTest(void);
	BOOL GetMCUVer(CString strCmd, CString& strVer);
	BOOL WriteDeviceID(CString& strSN);
	// Minh add 
	BOOL CommandToECU(CString& strID, const CString& command, const CString& respond);
	BOOL CommandToECU(CString& strID, const CString& command, const CString& respond,int tryCount, int waitingTime);
	BOOL CommandToECU(CString& strID, const CString& command, const CString& respond,CString & detectSeriousError, int tryCount, int waitingTime);
	BOOL CommandToECUFaWriteSN(CString& strID, const CString& command, const CString& respond);
	BOOL RadarDataTest(std::vector<double>& strID, const CString& command, const CString& strStartString);

	BOOL RadarDataTest(double& dValue, const CString& command, const CString& strStartString,const int requestIndx);



	BOOL RadarDataTest( std::vector<double> & strID0, std::vector<double> & strID1, std::vector<double> & strID2, std::vector<double> & strID3, const CString & command, const CString & strStartString );
	BOOL RadarDataTest( std::vector<double> & strID0, std::vector<double> & strID1, std::vector<double> & strID2, const CString & command, const CString & strStartString );
	//end minh add 
	BOOL ReadDeviceID(CString strCmd, CString& strSN);
	BOOL GetMIXTest(CString strVerCmd, CString& strResult);
	BOOL ResponseMode(CString strCmd, CString sRes, CString sAns, CString sInput, CString& sOut);
	BOOL ResponseMode1(CString strCmd, CString sStandard, CString sInput, CString& sOut);
	CString GetRADARSignalSentence(void);
	void HandlingRADARSignalSentence(int iRADARBank, CString& sRADAROutput);
	inline void SetCMDData(CString d) { m_strValue = d; }
	inline CString GetCMDData() { return m_strValue; }

	bool SendCmdDataToSOC(CString strCmd);
	BOOL ReadDataFromSOC(CString& strData, int nReadCnt = PARSE_BUF_SIZE, int nRepeat = 5);
	void ClearSerialBufferDuringReboot();
	
	
	bool SendBinaryDataToRadar(BYTE *byBuffer, size_t nBufferSize);
	std::string ToHalf(std::string str);
	bool ReadBinaryDataFromRadar(BYTE *byBuffer, size_t nBufferSize, size_t &nReadCnt, size_t nRepeat = 10);
	//string ToHalf(string str);
	static UINT ThreadUART(LPVOID lParam);

	int nSVnum;
	int nResponseTest;
	int index;
	BOOL m_bExitRxThread;
	BYTE m_bBuffer[PARSE_BUF_SIZE], m_bBuffer_Half[PARSE_BUF_SIZE];
private:
	CSP m_COMPort;
	CString m_strValue;

	RadarATPTestDlg *m_pRadarAtpTestDlg{ nullptr };
};

int PC2MCUlib::CalcChecksum(const std::wstring& buffer) const
{
	auto checksum = 0;
	for (const auto& it : buffer) {
		checksum ^= static_cast<int>(it);
	}

	return checksum;
}

int PC2MCUlib::CalcChecksum(CString& strBuffer) const
{
	auto checksum = 0;
	auto buffer = strBuffer.GetBuffer();
	const auto length = strBuffer.GetLength();
	for (auto i = 0; i < length; ++i) {
		checksum ^= static_cast<int>(*buffer);
		buffer++;
	}

	return checksum;
}

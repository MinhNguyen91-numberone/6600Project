#include "stdafx.h"
#include "SerialMCUCommunicatorCSP.h"
#include "RadarATPTestDlg.h"
SerialMCUCommunicatorCSP::SerialMCUCommunicatorCSP()
{
	BYTE m_bBuffer[PARSE_BUF_SIZE];
	ZeroMemory(m_bBuffer, sizeof(m_bBuffer));
}

SerialMCUCommunicatorCSP::~SerialMCUCommunicatorCSP()
{
	int index = 0;
}

BOOL SerialMCUCommunicatorCSP::Init(int nCOMport)
{
	CString strComport;
	strComport.Format(L"\\\\.\\COM%d", nCOMport);
	if (m_COMPort.Open(strComport.GetBuffer(), 115200) != CSP_OK)
	{
		CString strErrorMessage;
		strErrorMessage.Format(L"BOARD COM port %d fail!", nCOMport);
		return FALSE;
	}
	m_strValue = L"";
	return TRUE;
}

void SerialMCUCommunicatorCSP::Exit()
{
	Sleep(100);
	m_COMPort.Close();
	Sleep(100);
}

bool SerialMCUCommunicatorCSP::SendCmdDataToSOC(CString strCmd)
{
	m_COMPort.PurgeRxBuffer();
	DWORD dwBytes = 0;
	char cData[MY_BUFFER_LEN];
	int nLen = strCmd.GetLength();
	if (nLen < MY_BUFFER_LEN)
	{
		memset(cData, 0, sizeof(cData));
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK | WC_DEFAULTCHAR, strCmd.GetBuffer(nLen), nLen + 1, cData, nLen, 0, 0);
		if (m_COMPort.Write((BYTE*)cData, nLen + 1, &dwBytes) == CSP_OK)
		{
			if (strCmd == ATP_EXIT_CMD)
			{
				AfxMessageBox(strCmd);

			}
			WriteLogFile(L"SendCmdDataToSOC: " + strCmd);
			return true;
		}
	}
	return false;
}



BOOL SerialMCUCommunicatorCSP::ReadDataFromSOC(CString& strData, int nReadCnt, int nRepeat)
{
	int nRxDataCount = 0;
	int nCount = 0;
	int nCnt = nRepeat;
	DWORD dwBytes;
	BYTE bBuffer[PARSE_BUF_SIZE] = {};
	//unsigned char tmp, tmp1;
	strData.Empty();
	do
	{
		//if (m_COMPort.Read((BYTE*)&m_bBuffer_Half, nReadCnt, &dwBytes) == CSP_OK)
		if (m_COMPort.Read((BYTE*)&m_bBuffer, nReadCnt, &dwBytes) == CSP_OK)
		{
			nRxDataCount = (int)dwBytes;
			std::string str;
			if (nRxDataCount > 0)
			{
				//20221005Richard: Transfer All Bytes to CString to prevent cut string.
				for (int i = 0; i < nRxDataCount && i < PARSE_BUF_SIZE; i++)
				{
					if (m_bBuffer[i] == 0x00)
					{
						continue;
					}
					else
					{
						str += m_bBuffer[i];
						nCount++;
					}
				}
				strData = CA2T(str.c_str());
				WriteLogFile(L"ReadCmdDataFromSoc:\r\n***************Read*******************\r\n" + strData + L"\r\n***************end read***************\r\n");
				break;
			}
			else
			{
				Sleep(100);
				nCnt--;
			}
		}
		else
		{
			Sleep(100);
			nCnt--;
		}
	} while (nCnt > 0);
	TRACE(L"ReadDataFromSOC:%d time(s)\r\n", nRepeat - nCnt);
	if (strData.IsEmpty())
	{
		return FALSE;
	}
#ifdef LOG_ALL_DATA_FROM_MCU
	WriteLogFile(strData);
#endif
	return TRUE;
}



bool SerialMCUCommunicatorCSP::CommandToBoard(CString& strID, const CString& command, const CString& response, const int& sentTimeWait, const int& recieveTimeWait, const int& retryTime)
{
	int nCnt = retryTime;
	CString strTmp;
	BOOL bResult;
	int nLength = 0;
	int nFindToken = 0;
	bResult = FALSE;
	SendCmdDataToSOC(command);
	Sleep(sentTimeWait);
	do
	{
		strTmp.Empty();
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(recieveTimeWait);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(response);
			if (nFindToken != -1)
			{
				CString sss;
				if (GetResponseChecksum(strTmp.Right(nLength - nFindToken), sss))
				{
					int pos = sss.Find(response);

					if (pos == 0) {
						sss.Replace(response, L"");
					}
					sss = sss.Trim();
					strID = sss;
					bResult = TRUE;
					break;
				}
			}
		}
		nCnt--;
	} while (nCnt > 0);
	TRACE(L"WriteDeviceID:%d time(s)\r\n", TEST_TIMES - nCnt);
	return bResult;
}

bool SerialMCUCommunicatorCSP::GetResponseChecksum(CString str, CString& strResponse)
{
	int nFindToken = 0;
	int nLength = 0;
	int calchecksum;
	CString response;
	CString checksum = L"CS";
	CString calstr;
	nLength = str.GetLength();
	if (nLength != 0)
	{
		nFindToken = str.Find(L"*");
		if (nFindToken != -1)
		{
			response = str.Left(nFindToken);
			checksum = str.Right(nLength - nFindToken);
			checksum = checksum.TrimLeft(L"*");
			checksum = checksum.Left(2);
			calchecksum = CalcChecksum(response);
			calstr.Format(L"%02X", calchecksum);
			if ((calstr == checksum) || (SKIP_CS == checksum))
			{
				strResponse = response;
				return TRUE;
			}
		}
	}
	strResponse = str;
	return FALSE;//skipCRC
}

int SerialMCUCommunicatorCSP::CalcChecksum(CString& strBuffer) const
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



void SerialMCUCommunicatorCSP::SetRadarATPTestDlgPtr(RadarATPTestDlg* RadarTestDlg)
{
	m_pRadarAtpTestDlg = RadarTestDlg;
}

void SerialMCUCommunicatorCSP::WriteLogFile(const CString& strLogMessage)
{
	if (m_pRadarAtpTestDlg == nullptr) {
		return;
	}
	m_pRadarAtpTestDlg->logFile[index].Log(strLogMessage);
}

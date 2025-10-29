// PLCCurrent.cpp : implementation file
//

#include "stdafx.h"
#include "PLCCurrent.h"
#include "RadarATPTestDlg.h"
//#define	PARSE_BUF_SIZE			 (1024*16)
// PLCCurrent

IMPLEMENT_DYNAMIC(PLCCurrent, CWnd)

PLCCurrent::PLCCurrent()
{
	index = 0;
}

PLCCurrent::~PLCCurrent()
{
}

BEGIN_MESSAGE_MAP(PLCCurrent, CWnd)
END_MESSAGE_MAP()

void PLCCurrent::SetRadarATPTestDlgPtr(RadarATPTestDlg* RadarTestDlg)
{
	m_pRadarATPTestDlg2 = RadarTestDlg;
}
void PLCCurrent::WriteLogFile(const CString& strLogMessage)
{
	if (m_pRadarATPTestDlg2 == nullptr)
	{
		return;
	}
	m_pRadarATPTestDlg2->logFile[index].Log(strLogMessage);
	//m_pRadarATPTestDlg2->WriteLogFile(index, strLogMessage);
}
BOOL PLCCurrent::Init(int nCOMport /*= 1*/)
{
	CString strComport;
	strComport.Format(L"\\\\.\\COM%d",nCOMport); // \\.\COM1
	if(m_COMPort.Open(strComport.GetBuffer(), 115200 )==CSP_OPEN_PORT_FAIL)
	{
		MessageBox(L"Open PLC COM port fail!");
		//return FALSE;
		return true;
	}
	return TRUE;
}

BOOL PLCCurrent::Exit()
{
	if(m_COMPort.Close()==CSP_FAIL)
	{
		MessageBox(L"close PLC COM port fail!");
		return FALSE;
	}
	return TRUE;
}

/*BOOL PLCCurrent::ReqGpioStatus(CString strSendCmd, CString strRcvCmd)
{
	int nCnt= PLC_RETRY_TIMES;
	CString strResponseCmd=L"";
	do 
	{
		SendCmdDataToPLC(strSendCmd);
		Sleep(1000);
		if (ReadDataFromPLC(strResponseCmd)==FALSE)
		{
			Sleep(1000);
			nCnt--;
			continue;
		}
		if (strResponseCmd.CompareNoCase(strRcvCmd)==0)
		{
			return TRUE;
		} 
		else if(strResponseCmd.CompareNoCase(strRcvCmd)==0)
		{
			return FALSE;
		}
		nCnt--;
	} while (nCnt>0);

	return FALSE;
}

BOOL PLCCurrent::ReqPowerON(CString strCurrentCmd)
{
	int nCnt = PLC_RETRY_TIMES;
	CString strResponseCmd=L"";
	do 
	{
		SendCmdDataToPLC(strCurrentCmd);
		Sleep(150);
		if (ReadDataFromPLC(strResponseCmd)==FALSE)
		{
			Sleep(1000);
			nCnt--;
			continue;
		}
		if (strResponseCmd.Find(FACTORY_PLC_CMD_POWER_ON_OK))
			return TRUE;
		nCnt--;
	} while (nCnt>0);
	
	return FALSE;
}

*/
BOOL PLCCurrent::ArduinoCmd(CString sCmd, CString sResponse)
{
	int nCnt = PLC_RETRY_TIMES;
	CString strResponseCmd = L"";
	
	do
	{
		/*if (!ReadDataFromPLC(strResponseCmd))
		{
			TRACE(L"ReadDataFromPLC(strResponseCmd) fail!");
		}*/
		if (SendCmdDataToPLC(sCmd) == FALSE) {
			WriteLogFile(L"(Er)SendDataFromPLC Fail Retry!\r\n");
			nCnt--;
			Sleep(500);
			continue;

		}
		//Sleep(500);
		Sleep(500);
		if (ReadDataFromPLC(strResponseCmd) == FALSE)
		{
			Sleep(1000);
			WriteLogFile(L"(Er)ReadDataFromPLC Fail Retry!\r\n");
			nCnt--;
			continue;
			/*if (ReadDataFromPLC(strResponseCmd) == FALSE)
			{
				Sleep(1000);
				WriteLogFile(L"(Er)ReadDataFromPLC Fail Retey!\r\n");
				nCnt--;
				continue;
			}*/
		}
		if (strResponseCmd.Find(sResponse) !=-1)
		{
			return TRUE;
		}
		nCnt--;
	} while (nCnt>0);

	return FALSE;
}

BOOL PLCCurrent::ArduinoCmd(const CString sCmd, const CString sResponse, CString& strValue, int readtimeout, int sendTimeout)
{
	int nCnt = PLC_RETRY_TIMES;
	CString strResponseCmd = L"";
	do
	{
		if (SendCmdDataToPLC(sCmd) == FALSE) {
			Sleep(sendTimeout);
			WriteLogFile(L"(Er)SendDataFromPLC Fail Retry!\r\n");
			nCnt--;
			continue;
		
		}
		
		Sleep(sendTimeout);
		if (ReadDataFromPLC(strResponseCmd) == FALSE)
		{
			Sleep(readtimeout);
			WriteLogFile(L"(Er)ReadDataFromPLC Fail Retry!\r\n");
			nCnt--;
			continue;
		}
		if (strResponseCmd.Find(sResponse) != -1)
		{
			strResponseCmd.Replace(sResponse, L"");
			strResponseCmd.Trim();
			strValue = strResponseCmd;
			return TRUE;
		}
		nCnt--;
	} while (nCnt > 0);
	return FALSE;
}



BOOL PLCCurrent::ArduinoCmd(const CString sCmd, const CString sResponse, CString& strValue)
{
	int nCnt = PLC_RETRY_TIMES;
	CString strResponseCmd = L"";
	do
	{
		if (!ReadDataFromPLC(strResponseCmd))
		{
			TRACE(L"ReadDataFromPLC(strResponseCmd) fail!");
		}
		if (SendCmdDataToPLC(sCmd) == FALSE) {
			Sleep(1000);
			WriteLogFile(L"(Er)SendDataFromPLC Fail Retry!\r\n");
			nCnt--;
			continue;
		}
		
		Sleep(5000);
		if (ReadDataFromPLC(strResponseCmd) == FALSE)
		{
			if (ReadDataFromPLC(strResponseCmd) == FALSE)
			{
				Sleep(1000);
				WriteLogFile(L"(Er)ReadDataFromPLC Fail Retry!\r\n");
				nCnt--;
				continue;
			}
		}
		if (strResponseCmd.Find(sResponse) != -1)
		{
			strResponseCmd.Replace(sResponse, L"");
			strResponseCmd.Trim();
			strValue = strResponseCmd;
			return TRUE;
		}
		nCnt--;
	} while (nCnt > 0);
	return FALSE;
}

BOOL PLCCurrent::RequestBootMode(const CString sCmd, const CString sResponse)
{
	int nCnt = 3;
	CString strResponseCmd = L"";
	bool bResult = FALSE;
	do
	{
		if (SendCmdDataToPLC(sCmd) == FALSE) {
			Sleep(500);
			WriteLogFile(L"(Er)SendCmdDataToPLC Fail Retry!\r\n");
			nCnt--;
			continue;
		}
		Sleep(3000);
		if (ReadDataFromPLC(strResponseCmd) == FALSE)
		{
			Sleep(500);
			WriteLogFile(L"(Er)ReadDataFromPLC Fail Retry!\r\n");
			nCnt--;
			continue;
		}
		if (strResponseCmd.Find(sResponse) != -1)
		{
			strResponseCmd.Replace(sResponse, L"");
			strResponseCmd.Trim();
			return TRUE;
		}
		nCnt--;
		//SendCmdDataToPLC(sCmd);
		Sleep(3000);

	} while (nCnt > 0);
	return FALSE;
}





/*BOOL PLCCurrent::ReqDarkON(CString strCurrentCmd)
{
	int nCnt = PLC_RETRY_TIMES;
	CString strResponseCmd = L"";
	do
	{
		SendCmdDataToPLC(strCurrentCmd);
		Sleep(150);
		if (ReadDataFromPLC(strResponseCmd) == FALSE)
		{
			Sleep(1000);
			nCnt--;
			continue;
		}
		if (strResponseCmd.CompareNoCase(FACTORY_PLC_CMD_DARK_ON_OK) == 0)
			return TRUE;
		nCnt--;
	} while (nCnt>0);

	return FALSE;
}

BOOL PLCCurrent::ReqSwitchMA(CString strCurrentCmd)
{
	int nCnt = PLC_RETRY_TIMES;
	CString strResponseCmd = L"";
	do
	{
		SendCmdDataToPLC(strCurrentCmd);
		Sleep(150);
		if (ReadDataFromPLC(strResponseCmd) == FALSE)
		{
			Sleep(1000);
			nCnt--;
			continue;
		}
		if (strResponseCmd.Find(FACTORY_PLC_CMD_MA_SWITCH_OK))
			return TRUE;
		nCnt--;
	} while (nCnt>0);

	return FALSE;
}

BOOL PLCCurrent::ReqPowerOFF(CString strCurrentCmd)
{
	int nCnt = PLC_RETRY_TIMES;
	CString strResponseCmd=L"";
	do 
	{
		SendCmdDataToPLC(strCurrentCmd);
		Sleep(150);
		if (ReadDataFromPLC(strResponseCmd)==FALSE)
		{
			Sleep(1000);
			nCnt--;
			continue;
		}
		if (strResponseCmd.Find(FACTORY_PLC_CMD_POWER_OFF_OK))
			return TRUE;
		nCnt--;
	} while (nCnt>0);

	return FALSE;
}

BOOL PLCCurrent::ReqCurrentValue(CString strCurrentCmd, CString& getValue)
{
	int nCnt = PLC_RETRY_TIMES;
	getValue = L"";
	do
	{
		SendCmdDataToPLC(strCurrentCmd);
		Sleep(150);
		if (ReadDataFromPLC(getValue) == FALSE)
		{
			Sleep(1000);
			nCnt--;
			continue;
		}
		if (getValue != L"" && getValue != FACTORY_PLC_CMD_POWER_ON_OK && getValue != FACTORY_PLC_CMD_POWER_OFF_OK)
			return TRUE;
		nCnt--;
	} while (nCnt>0);

	return FALSE;
}*/
BOOL PLCCurrent::ReqBON(CString strCurrentCmd)
{
	int nCnt = PLC_RETRY_TIMES;
	CString strResponseCmd = L"";
	do
	{
		SendCmdDataToPLC(strCurrentCmd);
		Sleep(150);
		if (ReadDataFromPLC(strResponseCmd) == FALSE)
		{
			Sleep(1000);
			nCnt--;
			continue;
		}
		if (strResponseCmd.CompareNoCase(FACTORY_PLC_CMD_B_ON_OK) == 0)
			return TRUE;
		nCnt--;
	} while (nCnt>0);

	return FALSE;
}BOOL PLCCurrent::ReqIGNON(CString strCurrentCmd)
{
	int nCnt = PLC_RETRY_TIMES;
	CString strResponseCmd = L"";
	do
	{
		SendCmdDataToPLC(strCurrentCmd);
		Sleep(150);
		if (ReadDataFromPLC(strResponseCmd) == FALSE)
		{
			Sleep(1000);
			nCnt--;
			continue;
		}
		if (strResponseCmd.CompareNoCase(FACTORY_PLC_CMD_IGN_ON_OK) == 0)
			return TRUE;
		nCnt--;
	} while (nCnt>0);

	return FALSE;
}
#define BUFFER_LEN 20
BOOL PLCCurrent::SendCmdDataToPLC(CString strCmd)
{
	DWORD dwBytes = 0;
	//char cEnd = 0x0D;
	char cData[BUFFER_LEN];
	int nLen = strCmd.GetLength();
	if (nLen<BUFFER_LEN)
	{
		memset(cData,0,sizeof(cData));
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK|WC_DEFAULTCHAR, strCmd.GetBuffer(nLen),nLen+1, cData, nLen, 0, 0);
		if (strlen(cData) != 0) 
		{		
			if(m_COMPort.Write((BYTE*)cData, nLen+1, &dwBytes)== CSP_OK)
			{
				WriteLogFile(L"SendCmdDataToPLC: " + strCmd + L"\r\n");
				return TRUE;
			}
		}
		
	}
	return FALSE;
}

BOOL PLCCurrent::ReadDataFromPLC(CString& strData,int nRepeat/*=3*/)
{
	int nRxDataCount = 0;
	int nCount = 0;
	int nCnt = nRepeat;
	DWORD dwBytes;
	//BYTE bBuffer[4096] = {};
	//unsigned char tmp, tmp1;
	int nReadCnt = 4096;
	strData.Empty();
	memset(m_bBuffer, 0, sizeof(m_bBuffer));
	BYTE m_bBuffer2[PARSE_BUF_SIZE + 1];
	memset(m_bBuffer2, 0, sizeof(m_bBuffer2));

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
				for (int i = 0; i < nRxDataCount && i < nReadCnt; i++)
				{
					/*if (m_bBuffer[i] == 0x00 || m_bBuffer[i] == 0x0A || m_bBuffer[i] == 0x0D)
					{
						m_bBuffer[i] = 0x20;
					}*/
					/*if (m_bBuffer[i] == 0x00)
					{
						continue;
					}
					else
					{
						str += m_bBuffer[i];
						nCount++;
					}*/


					if (m_bBuffer[i] != 0x00)
					{
						m_bBuffer2[nCount++] = m_bBuffer[i];
					}
				}

				if (nCount > 0 && m_bBuffer2[nCount - 1] != 0x00)
				{
					m_bBuffer2[nCount++] = 0x00;
				}
				/*for (int i = 0; i < nRxDataCount && i < PARSE_BUF_SIZE; i++)
				{
					int j = 0;
					tmp = m_bBuffer_Half[i];
					tmp1 = m_bBuffer_Half[i + 1];
					m_bBuffer[j++] = tmp;
					continue;
					if (tmp == 162)
					{///第一個位元組是162，標誌著是全形字元
						AfxMessageBox(_T("全形"));
						m_bBuffer[j++] = (unsigned char)m_bBuffer_Half[i + 1] - 127;
						i++;
						continue;
					}
					else if (tmp > 162)
					{//漢字
						m_bBuffer[j++] = tmp;
						m_bBuffer[j++] = tmp1;
						i++;
						continue;
					}
					else if (tmp == 161 && tmp1 == 64)
					{///處理全形空格
					 //result += "";
						m_bBuffer[j++] = 32;
						i++;
					}
					else
					{
						m_bBuffer[j++] = tmp;
					}
				}*/
				//memcpy(m_bBuffer, m_bBuffer_Half, nRxDataCount);

				//str_out = ToHalf(str_in);
				//memcpy(str_out, str_in, , nRxDataCount);
				//for (int i = 0; i < nRxDataCount && i < PARSE_BUF_SIZE; i++)
				//{
					//m_bBuffer[i] = str_out[i];
				//}
				//strData = CA2T(str.c_str());
				CString tempString((const char *)&m_bBuffer2, nCount);
				strData = tempString;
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



// PC2MCUlib.cpp : implementation file
//

#include "stdafx.h"
#include "PC2MCUlib.h"

#include <regex>
#include <fstream>

#include "RadarATPTestDlg.h"

#include "byte_order_reverser.h"
//#define LOG_ALL_DATA_FROM_MCU

// PC2MCUlib

PC2MCUlib::PC2MCUlib()
{
	CString strBTMac[4] = {L""};
	int nWifiKbits=0;
	int nWifiKbits2=0;
	int nSVnum=0;
	int nResponseTest=0;
	int index=0;
	int nWIFIdBM = 0;
	BOOL m_bExitRxThread=FALSE;
	BYTE m_bBuffer[PARSE_BUF_SIZE];
	ZeroMemory(m_bBuffer,sizeof(m_bBuffer));
}

PC2MCUlib::~PC2MCUlib()
{

}

void PC2MCUlib::SetRadarATPTestDlgPtr(RadarATPTestDlg *pRadarTestDlg)
{
	m_pRadarAtpTestDlg = pRadarTestDlg;
}

void PC2MCUlib::WriteLogFile(const CString & strLogMessage)
{
	if (m_pRadarAtpTestDlg == nullptr) {
		return;
	}

	//m_pRadarAtpTestDlg->WriteLogFile(index, strLogMessage);
	m_pRadarAtpTestDlg->logFile[index].Log(strLogMessage);
}

void PC2MCUlib::WriteBufferToFile(char * szBuffer, const size_t nBufferSize)
{
	static size_t nFileCount = 0;
	std::string file_name(std::to_string(nFileCount++));
	ofstream out_file(file_name, std::ios::out | std::ios::binary);
	out_file.write(szBuffer, nBufferSize);
	out_file.close();
}

BOOL PC2MCUlib::Init(int nCOMport)
{
	CString strComport;
	strComport.Format(L"\\\\.\\COM%d", nCOMport);
	if (m_COMPort.Open(strComport.GetBuffer(), 115200) != CSP_OK)
	{
		CString strErrorMessage;
		strErrorMessage.Format(L"ECU COM port %d fail!", nCOMport);
		return FALSE;
	}
	m_bExitRxThread = FALSE;
	m_strValue = L"";
	return TRUE;
}

void PC2MCUlib::Exit()
{
	m_bExitRxThread = TRUE;
	Sleep(100);
	m_COMPort.Close();
	Sleep(100);
}

bool PC2MCUlib::SendCmdDataToSOC(CString strCmd)
{
	m_COMPort.PurgeRxBuffer();
	//20210714-Richard: Add for Radar ATP command (Seems need \r\n).
	strCmd.Append(MCU_ENTER_CMDMODE);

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

BOOL PC2MCUlib::ReadDataFromSOC(CString& strData, int nReadCnt /*= 4096*/, int nRepeat/*=5*/)
{
	int nRxDataCount = 0;
	int nCount = 0;
	int nCnt = nRepeat;
	DWORD dwBytes;
	//BYTE bBuffer[PARSE_BUF_SIZE] = {};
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
					/*if (m_bBuffer[i] == 0x00 || m_bBuffer[i] == 0x0A || m_bBuffer[i] == 0x0D)
					{
						m_bBuffer[i] = 0x20;
					}*/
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
				strData =CA2T(str.c_str());
				//CString tempString((const char *)&bBuffer, nCount);
				//strData = tempString;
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

void PC2MCUlib::ClearSerialBufferDuringReboot()
{
	
}

string PC2MCUlib::ToHalf(string str)
{
	string result = "";
	unsigned char tmp;
	unsigned char tmp1;
	CString CStr;

	/*tmp = str[0];
	tmp1 = str[1];
	CStr.Format(_T("%d"), tmp);
	AfxMessageBox(CStr);
	CStr.Format(_T("%d"), tmp1);
	AfxMessageBox(CStr);
	tmp = str[2];
	tmp1 = str[3];
	CStr.Format(_T("%d"), tmp);
	AfxMessageBox(CStr);
	CStr.Format(_T("%d"), tmp1);
	AfxMessageBox(CStr);
	tmp = str[4];
	tmp1 = str[5];
	CStr.Format(_T("%d"), tmp);
	AfxMessageBox(CStr);
	CStr.Format(_T("%d"), tmp1);
	AfxMessageBox(CStr);
	tmp = str[8];
	tmp1 = str[9];
	CStr.Format(_T("%d"), tmp);
	AfxMessageBox(CStr);
	CStr.Format(_T("%d"), tmp1);
	AfxMessageBox(CStr);*/
	CStr = str.c_str();
	//AfxMessageBox(CStr);
	for (unsigned int i = 0; i < str.length(); i++)
	{
		tmp = str[i];
		tmp1 = str[i + 1];
		//cout << "uchar:" << (int)tmp << endl;
		//if (tmp == 163) 
		if (tmp == 162)
		{///第一個位元組是163，標誌著是全形字元
		 //result += (unsigned char)str[i + 1] - 128;
			//AfxMessageBox(L"全形");
			result += (unsigned char)str[i + 1] - 127;
			i++;
			continue;
		}
		//else if (tmp > 163)
		else if (tmp > 162)
		{//漢字  
			result += str.substr(i, 2);
			i++;
			continue;
		}
		else if (tmp == 161 && tmp1 == 64)
			//else if (tmp == 162 && tmp1 == 161)
		{///處理全形空格  
		 //result += "";
			result += " ";
			i++;
		}
		else
		{
			result += str.substr(i, 1);
		}
	}
	CStr = result.c_str();
	//AfxMessageBox(CStr);
	return result;
}

bool PC2MCUlib::SendBinaryDataToRadar(BYTE * byBuffer, size_t nBufferSize)
{
	DWORD dwBytes = static_cast<DWORD>(nBufferSize);
	if (m_COMPort.Write(byBuffer, nBufferSize, &dwBytes) != CSP_OK)
	{
		return false;
	}
	return true;
}

bool PC2MCUlib::ReadBinaryDataFromRadar(BYTE * byBuffer, size_t nBufferSize, size_t &nReadCnt, size_t nRepeat)
{
	int nCount = nRepeat;
	DWORD dwBytes = 0;

	memset(byBuffer, 0, sizeof(nBufferSize));
	do
	{
		if (m_COMPort.Read(byBuffer, nReadCnt, &dwBytes) == CSP_OK)
		{
			if (dwBytes > 0)
			{
				nReadCnt = static_cast<size_t>(dwBytes);
				break;
			}
			else
			{
				Sleep(100);
				--nCount;
			}
		}
		else
		{
			Sleep(100);
			--nCount;
		}
	} while (nCount > 0);
	TRACE(L"ReadBinaryDataFromRadar:%d time(s)\r\n", nRepeat - nCount);

	if (dwBytes == 0)
	{
		return false;
	}
	return true;
}

UINT PC2MCUlib::ThreadUART(LPVOID lParam)
{
	PC2MCUlib* pMain = (PC2MCUlib*)lParam;
	int nRxDataCount = 0;
	int nBufCount = 0;
	int nRemainder = 0;
	int nDatalength = 0;
	BYTE bBuffer[100];
	DWORD dwBytes;
	CString strRcv;
	CString strTmp1;
	CString strTmp2;
	static int nVpointer = 0;
	memset(bBuffer, 0, sizeof(bBuffer));
	do
	{
		//To retrieve UART buffer data
		if (pMain->m_COMPort.Read((BYTE*)&bBuffer, 100, &dwBytes) == CSP_OK)
		{
			nRxDataCount = (int)dwBytes;
			if (nRxDataCount <= 0)
			{
				Sleep(50);
				continue;
			}
			else
			{
				CString strTmp = L"";
				strTmp2 = L"";
				for (int i = 0; i < nRxDataCount; i++)
				{
					strTmp.Format(L"%c", bBuffer[i]);
					strTmp2 += strTmp;
				}
				pMain->SetCMDData(strTmp2);
				/*
				{//Display Msg
					for (i=0;i<nRxDataCount;i++)
					{
						strTmp2.Format(L"0x%02X ",(unsigned char)bBuffer[i]);
						strRcv += strTmp2;
					}
					strTmp1.Format(L"Receive:(%d) ",nRxDataCount);
					//pMain->DisplayMsg(strTmp1+strRcv);
				}*/
				memset(bBuffer, 0, sizeof(bBuffer));
				Sleep(10);
			}
			Sleep(10);
		}
		else
		{
			Sleep(10);
		}
	} while (!pMain->m_bExitRxThread);

	return 0;
}

BOOL PC2MCUlib::SendRadarPowerCtrlCmd(CString strCmd)
{
	int nCnt = TEST_RETRY;// TEST_TIMES;
	CString strTmp;
	int nLength = 0;
	int nFindEnd = 0;
	int nFindToken = 0;
	int nErrFlag = 0;
	BOOL bResult = FALSE;
	strTmp.Empty();

	do
	{
		SendCmdDataToSOC(strCmd);
		Sleep(MY_SEND_WAIT);
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(RADAR_POW_CTRL_RESPONSE);
			if (nFindToken != -1)
			{
				if (GetResponseChecksum(strTmp.Right(nLength - nFindToken), strTmp))
				{
					strTmp = strTmp.TrimLeft(RADAR_POW_CTRL_RESPONSE);
					if (_ttoi(strTmp) == 0)  //0: FAIL, 1: PASS
						bResult = FALSE;
					else
						bResult = TRUE;
					break;
				}
			}
		}
		nCnt--;
	} while (nCnt > 0);
	TRACE(L"SendRadarPowerCtrlCmd:%d time(s)\r\n", TEST_RETRY - nCnt);
	return bResult;
}

BOOL PC2MCUlib::GetCPUVer(CString strCmd, CString& strVer)
{
	int nCnt = TEST_RETRY;// TEST_TIMES;
	CString strTmp;
	int nLength = 0;
	int nFindEnd = 0;
	int nFindToken = 0;
	int nErrFlag = 0;
	BOOL bResult = FALSE;
	
	strVer.Empty();

	do
	{
		Sleep(MY_ENTER_CMDMODE_SEND_WAIT);
		SendCmdDataToSOC(strCmd);
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_ENTER_CMDMODE_SEND_WAIT); //MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(RADAR_FW_RRB_CHECK_RESPONSE);
			if (nFindToken != -1)
			{
				if (GetResponseChecksum(strTmp.Right(nLength - nFindToken), strVer))
				{
					strVer = strVer.TrimLeft(RADAR_FW_RRB_CHECK_RESPONSE);
					strVer = strVer.Trim();
					if (strVer != L"0.0.0")
					{
						bResult = TRUE;
						break;
					}
					else
					{
						//AfxMessageBox(L"Get RADAR vresion error rety!!");
					}

				}
			}
		}
		nCnt--;
	} while (nCnt > 0);
	TRACE(L"GetMCUVer:%d time(s)\r\n", TEST_RETRY - nCnt);
	return bResult;
}


BOOL PC2MCUlib::GetRADARSN(CString strCmd, CString& strSN)//strCmd: command string for getting MCUFWVersion
														  // strSN: Output SN string for RADAR
{
	int nCnt = TEST_TIMES;
	CString strTmp;
	int nLength = 0;
	int nFindEnd = 0;
	int nFindToken = 0;
	int nErrFlag = 0;
	BOOL bResult;
	bResult = FALSE;
	strSN.Empty();

	do
	{
		SendCmdDataToSOC(strCmd);
		Sleep(MY_SEND_WAIT);
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(RADAR_SN_READ_RESPONSE);
			if (nFindToken != -1)
			{
				GetResponseChecksum(strTmp.Right(nLength - nFindToken), strSN);
				strTmp = RADAR_SN_READ_RESPONSE;
				nLength = strTmp.GetLength();
				strSN = strSN.Mid(nLength);
				bResult = TRUE;
				break;
			}
		}
		nCnt--;
	} while (nCnt > 0);
	TRACE(L"GetRADARSN:%d time(s)\r\n", TEST_TIMES - nCnt);
	return bResult;
}


BOOL PC2MCUlib::GetMIXTest(CString strCmd, CString& strResult)
{	
	BOOL bResult = FALSE;
	CString strTmp;
	int nCnt = 20;
	int nLength = 0;
	int nFindEnd = 0;
	int nFindToken = 0;
	int nErrFlag = 0;
	strResult.Empty();

	SendCmdDataToSOC(strCmd);
	do
	{
		//SendCmdDataToSOC(strCmd);
		Sleep(1000);
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(MIX_TEST_RESPONSE);
			if (nFindToken != -1)
			{
				if (GetResponseChecksum(strTmp.Right(nLength - nFindToken), strResult))
				{
					bResult = TRUE;
					break;
				}
			}
		}
		nCnt--;
		bResult = FALSE;
	} while (nCnt > 0);
	TRACE(L"MIXTEST:%d time(s)\r\n", TEST_TIMES - nCnt);
	return bResult;
}
BOOL PC2MCUlib::ResponseMode1(CString sCmd, CString sStandard, CString sInput, CString& sOut)//strcmd : The command that send to ECU for the ATP mode
{
	int nCnt = TEST_TIMES;
	CString strTmp;
	CString sResponse;
	int nLength = 0;
	int nFindEnd = 0;
	int nFindToken = 0;
	int nErrFlag = 0;

	nFindToken = sStandard.Find(L"=");
	sResponse = sStandard.Left(nFindToken + 1);
	do
	{
		if (sInput.IsEmpty())
		{
			SendCmdDataToSOC(sCmd);
		}
		else
		{
			SendCmdDataToSOC(sCmd + L" " + sInput);
		}
		Sleep(MY_SEND_WAIT);
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(sResponse);
			if (nFindToken != -1)
			{
				GetResponseChecksum(strTmp.Right(nLength - nFindToken), sOut);
				//return ((sStandard.CompareNoCase(sOut) == 0) ? TRUE : FALSE);
				return (sStandard== sOut ? TRUE : FALSE);
			}
		}
		nCnt--;
	} while (nCnt > 0);
	TRACE(L"ResponseMode1:%d time(s)\r\n", TEST_TIMES - nCnt);
	return FALSE;
}

BOOL PC2MCUlib::ResponseMode(CString sCmd, CString sRes, CString sAns, CString sInput, CString& sOut)//sCmd : The command that send to ECU
																									 //sRes : The Response Header
																									 //sAns : The expected answer string
																									 //sInput : The input parametes for this command																								 //sOut : The Output string that get from the ECU
{
	int nCnt = TEST_TIMES;
	CString strTmp;
	//CString strRst;
	int nLength = 0;
	int nFindEnd = 0;
	int nFindToken = 0;
	int nErrFlag = 0;

	if (!sInput.IsEmpty())
	{
		sCmd += L" " + sInput;
	}
	sAns = sRes + sAns;
	//SendCmdDataToSOC(sCmd);
	do
	{
		SendCmdDataToSOC(sCmd);
		if (sCmd == MIX_TEST_CMD)
		{
			Sleep(MY_ENTER_CMDMODE_SEND_WAIT);
		}
		else
		{
			Sleep(MY_SEND_WAIT);
		}
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(sRes);
			if (nFindToken != -1)
			{
				GetResponseChecksum(strTmp.Right(nLength - nFindToken), sOut);
				if (sCmd == ECU_SN_READ_CMD || sCmd == MIX_TEST_CMD)
				{
					CString sz1 = sOut;
					sOut.Replace(L" ", L"");
/*					CString sz1 = L"";

					for (int i = 0; i < sOut.GetLength(); i++)
					{
					    if(sOut.Trim
						sz1 += 
					}
					sOut.GetLength()
					//string sz2 = ToHalf(CT2A(sz1.GetBuffer())); //转化为非unicode
					std::string sz2 = CT2A(sz1.GetBuffer()); //转化为非unicode.
					string sz3 = ToHalf(sz2); //转化为非unicode
					CString cstr(sz3.c_str());//或者CString cstr(str.data());初始化时才行
					AfxMessageBox(L"ANS->" + sAns);
					AfxMessageBox(L"Rcv->" + cstr);
					return (sAns == cstr ? TRUE : FALSE);*/
					//AfxMessageBox(L"ANS->" + sAns);
					//AfxMessageBox(L"Rcv->" + sz1);
					//return TRUE;
					if (sCmd == MIX_TEST_CMD)
					{
						sOut = sOut.Left(10);
						if (sOut == L"MIX_TEST=1")
						{
							sOut = sAns;
							return TRUE;
						}
						else
						{
							return FALSE;
						}
					}
					else
					{ 
						return (sAns == sOut ? TRUE : FALSE);
					}
				}
				else
				{
					return (sAns == sOut ? TRUE : FALSE);
				}
			}
		}
		nCnt--;
/*		if (sCmd != MIX_TEST_CMD)
		{
			SendCmdDataToSOC(sCmd);
		}*/
	} while (nCnt > 0);
	TRACE(L"ResponseMode:%d time(s)\r\n", TEST_TIMES - nCnt);
	return FALSE;
}



CString PC2MCUlib::GetRADARSignalSentence(void) 
{
	int nCnt = TEST_TIMES;
	CString sRADAROutput;

	sRADAROutput.Empty();
	Sleep(MY_ENTER_CMDMODE_SEND_WAIT);
	do
	{
		if (ReadDataFromSOC(sRADAROutput))
		{
			break;
		}
		else
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
	} while (nCnt > 0);
	return(sRADAROutput);
	//TRACE(L"GetRADARSignalSentence:%d time(s)\r\n", TEST_TIMES - nCnt);
}

void PC2MCUlib::HandlingRADARSignalSentence(int iRADARBank, CString& sRADAROutput)//strcmd : The command that send to ECU for the RRF mode
														//bResult 
{
	int nCnt = TEST_TIMES;
	CString strTmp;
	CString strRst;
	int nLength = 0;
	int nFindEnd = 0;
	int nFindToken = 0;
	int nErrFlag = 0;

	sRADAROutput.Empty();
	do
	{
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			switch (iRADARBank)
			{
			case 0:
				nFindToken = strTmp.Find(SIGNAL_TEST_G0_SENTENCE);
				break;
			case 1:
				nFindToken = strTmp.Find(SIGNAL_TEST_G1_SENTENCE);
				break;
			}
			if (nFindToken != -1)
			{
				if(GetResponseChecksum(strTmp.Right(nLength - nFindToken - 7), strRst))
				{ 
					sRADAROutput = strRst;
					break;
				}
			}
		}
	} while (nCnt > 0);

	TRACE(L"HandlingRADARSignalSentence:%d time(s)\r\n", TEST_TIMES - nCnt);
}
BOOL PC2MCUlib::WriteRADARSN(CString& strID, int slen)
{
	int nCnt = TEST_TIMES;
	CString strTmp;
	BOOL bResult;
	int nLength = 0;
	int nFindToken = 0;
	bResult = FALSE;

	//20210714-Richard: Do not need to add date and line information.
	/*if (strID.GetLength() != (slen + 13))
	{
	return bResult;
	}*/

	//strTmp = strID;
	strTmp.Format(L"%s%s", RADAR_SN_WRITE_CMD, strID);

	SendCmdDataToSOC(strTmp);
	Sleep(MY_SEND_WAIT);

	do
	{
		strTmp.Empty();
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			if (strTmp.Find(RADAR_SN_WRITE_RESPONSE))//If the string "WSN_TEST=1" been found then messn
			{
				bResult = TRUE;
				nFindToken = strTmp.Find(RADAR_SN_WRITE_RESPONSE);
				if (nFindToken != -1)
				{
					GetResponseChecksum(strTmp.Right(nLength - nFindToken), strID);
				}
				break;
			}
		}
		nCnt--;
	} while (nCnt > 0);
	TRACE(L"WriteDRADARID:%d time(s)\r\n", TEST_TIMES - nCnt);
	return bResult;
}

BOOL PC2MCUlib::ReadRADARSN(CString& strID, int slen)
{
	int nCnt = TEST_TIMES;
	CString strTmp;
	BOOL bResult;
	int nLength = 0;
	int nFindToken = 0;
	bResult = FALSE;

	strTmp = strID;

	SendCmdDataToSOC(RADAR_SN_READ_CMD);
	Sleep(MY_SEND_WAIT);
	do
	{
		strTmp.Empty();
		if (ReadDataFromSOC(strTmp) == FALSE)//
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(RADAR_SN_READ_RESPONSE);
			if (nFindToken != -1)
			{
				CString sss;

				if (GetResponseChecksum(strTmp.Right(nLength - nFindToken), sss))
				{
					sss = sss.TrimLeft(RADAR_SN_READ_RESPONSE);
					//if (sss.CompareNoCase(strID) == 0)//_ttoi(sss) == 1)
					if (sss == strID)
					{
						bResult = TRUE;
					}
					else
					{
						bResult = FALSE;
					}
					break;
				}
			}
		}
		nCnt--;
	} while (nCnt > 0);
	TRACE(L"ReadRADARID:%d time(s)\r\n", TEST_TIMES - nCnt);
	return bResult;
}
BOOL PC2MCUlib::ResetSystem(void)
{
	int nCnt = TEST_TIMES;
	CString strTmp;
	BOOL bResult;
	int nLength = 0;
	int nFindToken = 0;
	bResult = FALSE;
	do
	{
		EnterCmdMode();
		SendCmdDataToSOC(MCU_RESET_SYSTEM);
		Sleep(MY_RESET_SYSTEM_SEND_WAIT);
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(MCU_RESET_SYSTEM_DONE);
			TRACE(L"ResetSystem-MCU_RESETTING_SYSTEM=%s\r\n", strTmp);
			if (nFindToken != -1)
			{
				TRACE(L"ResetSystem-MCU_RESET_SYSTEM_DONE=%s\r\n", strTmp);
				bResult = TRUE;
				break;
			}
		}
		nCnt--;
	} while (nCnt > 0);
	TRACE(L"ResetSystem:%d time(s)\r\n", TEST_TIMES - nCnt);
	return bResult;
}

BOOL PC2MCUlib::SuspendSystem(void)
{
	BOOL bResult;
	int nCnt = TEST_TIMES;
	CString strTmp;
	int nLength = 0;
	int nFindEnd = 0;
	int nFindToken = 0;
	int nErrFlag = 0;
	bResult = FALSE;

	do
	{
		SendCmdDataToSOC(SLEEP_SYSTEM_CMD);
		Sleep(MY_SEND_WAIT);
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(FACTORY_CMD_SLEEP_SYSTEM);
			if (nFindToken != -1)
			{
				CString sss;
				if (GetResponseChecksum(strTmp.Right(nLength - nFindToken), sss))
				{
					sss = sss.TrimLeft(FACTORY_CMD_SLEEP_SYSTEM);
					if (_ttoi(sss) == 1)
						bResult = TRUE;
					else
						bResult = FALSE;
					break;
				}
			}
		}
		nCnt--;
	} while (nCnt > 0);

	Sleep(6000);

	return bResult;
}

BOOL PC2MCUlib::EnterCmdMode(void)
{
	SendCmdDataToSOC(MCU_ENTER_CMDMODE);
	Sleep(MY_SEND_WAIT);
	SendCmdDataToSOC(MCU_ENTER_CMDMODE);
	Sleep(MY_SEND_WAIT);
	SendCmdDataToSOC(MCU_ENTER_CMDMODE);
	Sleep(MY_SEND_WAIT);
	return TRUE;
}

BOOL PC2MCUlib::SendCmd(CString strcmd, DWORD waitcmd)
{
	int nCnt = TEST_TIMES*2;
	CString strTmp;
	CString strLog;
	BOOL bResult;
	int nLength = 0;
	int nFindToken = 0;
	int nFindTokenNG = 0;
	bResult = FALSE;
	SendCmdDataToSOC(strcmd);
	Sleep(waitcmd);
	do
	{
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(L"ok");
			TRACE(L"SendCmd=%s\r\n", strTmp);
			if (nFindToken != -1)
			{
				TRACE(L"SendCmd-DONE=%s\r\n", strTmp);
				bResult = TRUE;
				break;
			}
			nFindTokenNG = strTmp.Find(L"ng");
			if (nFindTokenNG != -1)
			{
				strLog.Format(L"SendCmd: get ng");
				SendCmdDataToSOC(strcmd);
				Sleep(waitcmd);
			}
		}
		nCnt--;
		strLog.Format(L"SendCmd: get : ", strTmp);
		strLog.Format(L"SendCmd: retry %d [%s]", TEST_TIMES * 2 - nCnt, strcmd);
		WriteLogFile(strLog);
	} while (nCnt > 0);
	TRACE(L"SendCmd:%d time(s)\r\n", TEST_TIMES - nCnt);
	Sleep(MY_SEND_WAIT);
	return bResult;
}

BOOL PC2MCUlib::SendCmdRetry(CString strcmd, DWORD waitcmd, int retrytimes)
{
	int nCnt;
	CString strTmp;
	CString strLog;
	BOOL bResult;
	int nLength = 0;
	int nFindToken = 0;
	nCnt = retrytimes;
	bResult = FALSE;
	do
	{
		SendCmdDataToSOC(strcmd);
		Sleep(waitcmd);
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(L"ok");
			TRACE(L"SendCmd=%s\r\n", strTmp);
			if (nFindToken != -1)
			{
				TRACE(L"SendCmd-DONE=%s\r\n", strTmp);
				bResult = TRUE;
				break;
			}
		}
		nCnt--;
		strLog.Format(L"SendCmdRetry: retry %d [%s]", retrytimes - nCnt, strcmd);
		WriteLogFile(strLog);
	} while (nCnt > 0);
	TRACE(L"SendCmd:%d time(s)\r\n", retrytimes - nCnt);
	return bResult;
}

BOOL PC2MCUlib::GetResponseChecksum(CString str, CString & strResponse)//input str, output strResponse, BOOL retrun value FALSE:not found, TRUE : found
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
	//return TRUE;
}
BOOL PC2MCUlib::CheckATPMode(void)
{
	int nCnt = 5;
	CString strTmp;
	BOOL bResult;
	int nLength = 0;
	int nFindToken = 0;
	bResult = FALSE;
	SendCmdDataToSOC(ATP_MODE_CMD);
	Sleep(MY_SEND_WAIT);
	do
	{
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(ATP_MODE_RESPONSE);
			if (nFindToken != -1)
			{
				CString sss;
				if (GetResponseChecksum(strTmp.Right(nLength - nFindToken), sss))
				{
					sss = sss.TrimLeft(ATP_MODE_RESPONSE);
					if (_ttoi(sss) == 1)
						bResult = TRUE;
					else
						bResult = FALSE;
					break;
				}
			}
		}
		nCnt--;
		Sleep(200);
	} while (nCnt > 0);
	return bResult;
}
BOOL PC2MCUlib::CheckCANTest(void)
{
	int nCnt = 5;
	CString strTmp;
	BOOL bResult;
	int nLength = 0;
	int nFindToken = 0;
	bResult = FALSE;
	SendCmdDataToSOC(CAN_TEST_CMD);
	Sleep(MY_SEND_WAIT);
	do
	{
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(CAN_TEST_RESPONSE);
			if (nFindToken != -1)
			{
				CString sss;
				if (GetResponseChecksum(strTmp.Right(nLength - nFindToken), sss))
				{
					sss = sss.TrimLeft(CAN_TEST_RESPONSE);
					if (_ttoi(sss) == 1)
						bResult = TRUE;
					else
						bResult = FALSE;
					break;
				}
			}
		}
		nCnt--;
		Sleep(200);
	} while (nCnt > 0);
	return bResult;
}
BOOL PC2MCUlib::GetMCUVer(CString strCmd, CString& strVer)
{
	int nCnt = TEST_TIMES;
	CString strTmp;
	int nLength = 0;
	int nFindEnd = 0;
	int nFindToken = 0;
	int nErrFlag = 0;
	BOOL bResult;
	bResult = FALSE;
	strVer.Empty();
	if (!ReadDataFromSOC(strTmp))
	{
		TRACE(L"ReadDataFromSOC(strTmp)");
	}
	do
	{
		SendCmdDataToSOC(strCmd);
		Sleep(200);
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(ECU_FW_CHECK_RESPONSE);
			if (nFindToken != -1)
			{
				if (GetResponseChecksum(strTmp.Right(nLength - nFindToken), strVer))
				{
					strVer = strVer.TrimLeft(ECU_FW_CHECK_RESPONSE);
					strVer = strVer.Trim();
					bResult = TRUE;
					break;
				}
			}
		}
		nCnt--;
	} while (nCnt > 0);
	TRACE(L"GetMCUVer:%d time(s)\r\n", TEST_TIMES - nCnt);
	return bResult;
}




// write SN to the device. overload. 
BOOL PC2MCUlib::CommandToECU(CString& strID, const CString&command, const CString& response) {
	int nCnt = TEST_TIMES;
	CString strTmp;
	BOOL bResult;
	int nLength = 0;
	int nFindToken = 0;
	bResult = FALSE;
	SendCmdDataToSOC(command);
	Sleep(MY_SEND_WAIT);
	do
	{
		strTmp.Empty();
		
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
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
						// Remove response from sss
						sss.Replace(response, L"");
					}
					sss = sss.Trim();
					/*sss = sss.TrimLeft(response);
					sss = sss.Trim();*/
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

BOOL PC2MCUlib::CommandToECU(CString& strID, const CString& command, const CString& response, int tryCount, int waitingTime)
{
	int nCnt = tryCount;
	CString strTmp;
	BOOL bResult;
	int nLength = 0;
	int nFindToken = 0;
	bResult = FALSE;
	SendCmdDataToSOC(command);
	Sleep(waitingTime);
	do
	{
		strTmp.Empty();
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(waitingTime);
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
						// Remove response from sss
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


//BOOL PC2MCUlib::WriteDeviceID(CString& strID)
//{
//	int nCnt = TEST_TIMES;
//	CString strTmp;
//	BOOL bResult;
//	int nLength = 0;
//	int nFindToken = 0;
//	bResult = FALSE;
//
//	strTmp.Format(L" %s", strID);
//	SendCmdDataToSOC(ECU_SN_WRITE_CMD + strTmp);
//	Sleep(MY_SEND_WAIT);
//	do
//	{
//		strTmp.Empty();
//		if (ReadDataFromSOC(strTmp) == FALSE)
//		{
//			Sleep(MY_READ_WAIT);
//			nCnt--;
//			continue;
//		}
//		nLength = strTmp.GetLength();
//		if (nLength != 0)
//		{
//			nFindToken = strTmp.Find(ECU_SN_WRITE_RESPONSE);
//			if (nFindToken != -1)
//			{
//				CString sss;
//				if (GetResponseChecksum(strTmp.Right(nLength - nFindToken), sss))
//				{
//					sss = sss.TrimLeft(ECU_SN_WRITE_RESPONSE);
//					if (_ttoi(sss) == 0)
//						bResult = TRUE;
//					else
//						bResult = FALSE;
//					break;
//				}
//			}
//		}
//		nCnt--;
//	} while (nCnt > 0);
//	TRACE(L"WriteDeviceID:%d time(s)\r\n", TEST_TIMES - nCnt);
//	return bResult;
//}


BOOL PC2MCUlib::ReadDeviceID(CString strCmd, CString& strSN)
{
	int nCnt = TEST_TIMES;
	CString strTmp;
	int nLength = 0;
	int nFindEnd = 0;
	int nFindToken = 0;
	int nErrFlag = 0;
	BOOL bResult;
	bResult = FALSE;
	strSN.Empty();
	do
	{
		SendCmdDataToSOC(strCmd);
		Sleep(200);
		if (ReadDataFromSOC(strTmp) == FALSE)
		{
			Sleep(MY_READ_WAIT);
			nCnt--;
			continue;
		}
		nLength = strTmp.GetLength();
		if (nLength != 0)
		{
			nFindToken = strTmp.Find(ECU_SN_READ_RESPONSE);
			if (nFindToken != -1)
			{
				if (GetResponseChecksum(strTmp.Right(nLength - nFindToken), strSN))
				{
					strTmp = ECU_SN_READ_RESPONSE;
					nLength = strTmp.GetLength();
					strSN=strSN.Mid(nLength);
					strSN = strSN.Trim();
					bResult = TRUE;
					break;
				}
			}
		}
		nCnt--;
	} while (nCnt > 0);
	TRACE(L"ReadDeviceID:%d time(s)\r\n", TEST_TIMES - nCnt);
	return bResult;
}

#include "stdafx.h"
#include "PC2ESP32.h"
#define REQ_ECU_ON L"REQ_ECU_ON"
#define REQ_ECU_ON_OK L"RES_ECU_ON_OK"
#define REQ_ECU_OFF L"REQ_ECU_OFF"
#define REQ_ECU_OFF_OK L"RES_ECU_OFF_OK"
bool PC2ESP32::CommandToBoard(CString& strID, const CString& command, const CString& response, const int& sentTimeWait, const int& recieveTimeWait, const int& retryTime)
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

BOOL PC2ESP32::ReqBON()
{
	CString strID;
	CommandToBoard(strID, REQ_ECU_ON, REQ_ECU_ON_OK,  300, 300, 3);
	return 0;
}

BOOL PC2ESP32::ReqBOFF()
{
	CString strID;
	CommandToBoard(strID, REQ_ECU_OFF, REQ_ECU_OFF_OK, 300, 300, 3);
	return 0;
}

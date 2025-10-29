#include "stdafx.h"
#include "MESProcess.h"
//#include "Global.h"

CMESProcess::CMESProcess()
{
	memset(m_szStationName, 0, sizeof(m_szStationName));
	memset(m_szSN, 0, sizeof(m_szSN));
	memset(m_szCSN, 0, sizeof(m_szCSN));
	strcpy(m_szCSN, "N/A");
	memset(m_szEmpNO, 0, sizeof(m_szEmpNO));
	memset(m_szResult, 0, sizeof(m_szResult));
	memset(m_szResultData, 0, sizeof(m_szResultData));
	//m_TGSConn.OpenConnection();
}

CMESProcess::~CMESProcess()
{
	//m_TGSConn.CloseConnection();
}

void CMESProcess::Init()
{
	memset(m_szStationName, 0, sizeof(m_szStationName));
	memset(m_szSN, 0, sizeof(m_szSN));
	memset(m_szCSN, 0, sizeof(m_szCSN));
	strcpy(m_szCSN, "N/A");
	memset(m_szEmpNO, 0, sizeof(m_szEmpNO));
	memset(m_szResult, 0, sizeof(m_szResult));
	memset(m_szResultData, 0, sizeof(m_szResultData));
	m_TGSConn.OpenConnection();
}

void CMESProcess::Exit()
{
	m_TGSConn.CloseConnection();
}

/*
int CMESProcess::CheckEmpNO_ASCII(char* szEmpNO, char* szStation,char** szNGACK)   //cmd1
{
	memset(m_szStationName, 0, sizeof(m_szStationName));
	memset(m_szEmpNO, 0, sizeof(m_szEmpNO));
	strcpy(m_szEmpNO, szEmpNO);
	strcpy(m_szStationName, szStation);

	char szData[512];
	memset(szData, 0, sizeof(szData));
	sprintf(szData, "%s;%s;", m_szStationName, m_szEmpNO);
	TRACE("Send Emp No %s\r\n", szData);
	m_TGSConn.SendData(CMD_1, szData);

	return m_TGSConn.GetACKMsg_ASCII(szNGACK);
}
*/

int CMESProcess::CheckEmpNO(WCHAR* wszEmpNO, WCHAR* wszStation,WCHAR** wszNGACK)   //cmd1
{
	// 	if (wszEmpNO == NULL || wcslen(wszEmpNO) == 0)
	// 	{
	// 		return ERR_PARAM;
	// 	}
	// 	if (wszStation == NULL || wcslen(wszStation) == 0)
	// 	{
	// 		return ERR_PARAM;
	// 	}
	if (!m_TGSConn.GetConnectStatus())
	{
		m_TGSConn.OpenConnection();
	}
	memset(m_szStationName, 0, sizeof(m_szStationName));
	memset(m_szEmpNO, 0, sizeof(m_szEmpNO));
	CTGSConnection::WCharToChar(wszEmpNO, m_szEmpNO );
	CTGSConnection::WCharToChar(wszStation, m_szStationName );
	char szData[512];
	memset(szData, 0, sizeof(szData));
	sprintf(szData, "%s;%s;", m_szStationName, m_szEmpNO);
	TRACE("Send Emp No %s\r\n", szData);
	m_TGSConn.SendData(CMD_1, szData);
	return m_TGSConn.GetACKMsg(wszNGACK);
}

int CMESProcess::CheckSNNO(WCHAR* wszSN, WCHAR** wszNGACK) //cmd2     //Victor_141209    add [return station_name]
{
	if (!m_TGSConn.GetConnectStatus())
	{
		m_TGSConn.OpenConnection();
	}
	memset(m_szSN, 0, sizeof(m_szSN));
	CTGSConnection::WCharToChar(wszSN, m_szSN);
	char szData[512];
	memset(szData, 0, sizeof(szData));
	if(strlen(m_szStationName) == 0)
	{
		strcpy(m_szStationName, "No Station Name");
	}
	sprintf(szData, "%s;%s;", m_szStationName, m_szSN);
	TRACE("Send SN %s\r\n", szData);
	m_TGSConn.SendData(CMD_2, szData);
	return m_TGSConn.GetACKMsg(wszNGACK);
}

/*
int CMESProcess::CheckSNNO_ASCII(char* szSN, char** szNGACK)
{
	memset(m_szSN, 0, sizeof(m_szSN));
	strcpy(m_szSN, szSN);
	char szData[512];
	memset(szData, 0, sizeof(szData));
	if(strlen(m_szStationName) == 0)
	{
		strcpy(m_szStationName, "No Station Name");
	}
	sprintf(szData, "%s;%s;", m_szStationName, m_szSN);
	TRACE("Send SN %s\r\n", szData);
	m_TGSConn.SendData(CMD_2, szData);
	return m_TGSConn.GetACKMsg_ASCII(szNGACK);
}
*/

int CMESProcess::SendResult(BOOL bRes, WCHAR** szNGACK, char* szCSN/* = NULL*/)  //cmd3
{
	if (!m_TGSConn.GetConnectStatus())
	{
		m_TGSConn.OpenConnection();
	}
	char szResString[8] ={0};
	strcpy(szResString, "NG");
	if (bRes)
	{
		strcpy(szResString, "OK");
	}
	return SendResult(szResString, szNGACK, szCSN);
}

int CMESProcess::SendResult(char* szRes, WCHAR** szNGACK, char* szCSN/* = NULL*/)  //cmd3
{
	if (!m_TGSConn.GetConnectStatus())
	{
		m_TGSConn.OpenConnection();
	}
	if (szCSN != NULL)
	{
		memset(m_szCSN, 0, sizeof(m_szCSN));
		strcpy(m_szCSN, szCSN);
	}

	if (CreateReslut(szRes))
	{
		TRACE("Send Result %s\r\n", m_szResult);
		m_TGSConn.SendData(CMD_3, m_szResult);
		return m_TGSConn.GetACKMsg(szNGACK);
	}
	return ERR_CMD;
}

/*
int CMESProcess::SendResult_ASCII(char* szRes, char** szNGACK, char* szCSN)  //cmd3
{
	if (szCSN != NULL)
	{
		memset(m_szCSN, 0, sizeof(m_szCSN));
		strcpy(m_szCSN, szCSN);
	}

	if (CreateReslut(szRes))
	{
		TRACE("Send Result %s\r\n", m_szResult);
		m_TGSConn.SendData(CMD_3, m_szResult);
		return m_TGSConn.GetACKMsg_ASCII(szNGACK);
	}
	return ERR_CMD;
}
*/

int CMESProcess::SendResultData(char* szResultData,  WCHAR** szNGACK) //cmd5
{
	if (!m_TGSConn.GetConnectStatus())
	{
		m_TGSConn.OpenConnection();
	}
	if (CreateResultData(szResultData))
	{
		TRACE("Send ResultData %s\r\n", m_szResultData);
		m_TGSConn.SendData(CMD_5, m_szResultData);
		return m_TGSConn.GetACKMsg(szNGACK);
	}
	return ERR_CMD;
}

int CMESProcess::SendResultData_ASCII(char* szResultData,  char** szNGACK) //cmd5
{
	if (CreateResultData(szResultData))
	{
		TRACE("Send ResultData %s\r\n", m_szResultData);
		m_TGSConn.SendData(CMD_5, m_szResultData);
		return m_TGSConn.GetACKMsg_ASCII(szNGACK);
	}
	return ERR_CMD;
}


bool CMESProcess::CreateReslut(char* szRes)
{
	if(szRes == NULL)
	{
		return false;
	}
	memset(m_szResult, 0, sizeof(m_szResult));

  sprintf(m_szResult, "%s;%s;%s;%s;%s;", m_szStationName, m_szEmpNO, m_szSN, m_szCSN, szRes);
	return true;
}

bool CMESProcess::CreateResultData(char* szResultData)
{
	memset(m_szResultData, 0, sizeof(m_szResultData));
  sprintf(m_szResultData, "%s;%s;%s;%s;", m_szStationName, m_szEmpNO, m_szSN, szResultData);
	return true;
}

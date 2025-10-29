#include "stdafx.h"
#include "TGSConnection.h"

#include "Global.h"

CTGSConnection::CTGSConnection()
{
	m_hInstLibrary = NULL;
	m_SendDataFunnc  = NULL;
	m_OpenConnFunc  = NULL;
	m_CloseConnFunc   = NULL;
	m_iLen = 0;
	m_bConnected = FALSE;
	m_bLoadDLLOK = false;
	memset(m_cData, 0, sizeof(m_cData));
	memset(m_wszData, 0, sizeof(m_wszData));
	if (!LoadDLL())
	{
		AfxMessageBox(_T("¸ü¤JSajetConnect.dll¥¢±Ñ!!"));
	}
	else
	{
		m_bLoadDLLOK = true;
	}
}



CTGSConnection::~CTGSConnection()
{
	ReleaseDLL();
}

bool  CTGSConnection::OpenConnection()
{
	if (m_OpenConnFunc && m_OpenConnFunc() )
	{
		m_bConnected = TRUE;
		return TRUE;
	}
	m_bConnected = FALSE;
	return FALSE;
}
void CTGSConnection::CloseConnection()
{
	if (m_CloseConnFunc)
	{
		m_CloseConnFunc();
	}
	m_bConnected = FALSE;
}
bool CTGSConnection::SendData(int iCmdID, char* pData)
{
	m_iLen = strlen(pData);
	if (m_iLen < MAX_CHAR && m_iLen > 0)
	{
		memset(m_cData, 0, MAX_CHAR);
		strcpy(m_cData, pData);
		if (m_SendDataFunnc)
		{
			bool bRes =m_SendDataFunnc(iCmdID, m_cData, &m_iLen);
			if (bRes == true && m_iLen > 0)
			{
				m_cData[m_iLen] = 0;
				return bRes;
			}
		}
	}
	return false;

}

int  CTGSConnection::GetACKMsg_ASCII(char** pData)
{
	if (m_iLen)
	{
		if (strstr(m_cData, "OK;") ==NULL)
		{
			*pData=  m_cData;
			return ACK_NG;
		}
		else
			return ACK_OK;
	}
	return ACK_NULL;
}


int  CTGSConnection::GetACKMsg(WCHAR** pData)
{
	if (m_iLen)
	{
		if (strstr(m_cData, "OK;") ==NULL)
		{
			memset(m_wszData, 0, sizeof(m_wszData));
			CharToWChar(m_cData, m_wszData);
			*pData = m_wszData;
			return ACK_NG;
		}
		return ACK_OK;
	}
	return ACK_NULL;
}

BOOL CTGSConnection::LoadDLL()
{
	m_hInstLibrary =  LoadLibrary(_T("SajetConnect.dll"));
	if (m_hInstLibrary)
	{
		m_OpenConnFunc  = (OpenConnFunc) GetProcAddress(m_hInstLibrary, "SajetTransStart");
		m_CloseConnFunc = (CloseConnFunc)GetProcAddress(m_hInstLibrary,"SajetTransClose");
		m_SendDataFunnc = (SendDataFunnc) GetProcAddress(m_hInstLibrary,"SajetTransData");
		return TRUE;
	}
	return FALSE;
}


void CTGSConnection::ReleaseDLL(void)
{
	if (m_hInstLibrary)
	{
		FreeLibrary(m_hInstLibrary);
	}
}


BOOL CTGSConnection::CharToWChar(const char* szSource, WCHAR* szDes)
{
	if (szDes == NULL)
		return 0;
	int iLen = MultiByteToWideChar(CP_ACP,0,szSource,-1,NULL,0);
	if (iLen == 0)
		return 0;

	int result = ::MultiByteToWideChar(CP_ACP, 0, szSource, -1,
		szDes, iLen);
	ASSERT(szDes == NULL || result <= (int)iLen);
	if (result > 0)
		szDes[result-1] = 0;
	return result;
}

BOOL CTGSConnection::WCharToChar(const WCHAR* szSource, char* szDes)
{
	int iLen = 0;
	if (szDes == NULL)
		return 0;
	//size_t ui =
	iLen = ::WideCharToMultiByte(CP_ACP, 0, szSource, -1, NULL, 0, NULL, NULL);

	if (iLen == 0)
		return 0;

	int result = ::WideCharToMultiByte(CP_ACP, 0, szSource, -1,
		szDes, iLen+1, NULL, NULL);
	DWORD dwErr = GetLastError();
	ASSERT(szDes == NULL || result <= iLen+1);
	if (result > 0)
		szDes[result-1] = 0;
	return result;
}

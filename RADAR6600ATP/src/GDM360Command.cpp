// GDM360Command.cpp : implementation file
//

#include "stdafx.h"
#include "GDM360Command.h"


// GDM360Command


IMPLEMENT_DYNAMIC(GDM360Command, CWnd)

GDM360Command::GDM360Command()
{
	m_strLog = L"";
	m_nMeter = 0;
	dMinValue = 0.0;
	dMaxValue = 0.0;
}

GDM360Command::~GDM360Command()
{
}


BEGIN_MESSAGE_MAP(GDM360Command, CWnd)
END_MESSAGE_MAP()

BOOL GDM360Command::Init(int nCOMport)
{
	CString strComport;
	strComport.Format(L"\\\\.\\com%d",nCOMport);
	if(m_COMPort.Open(strComport.GetBuffer(), 2400, TRUE )==CSP_OPEN_PORT_FAIL)
	{
		m_strLog.Format(L"Open fail");
		return FALSE;
	}
	return TRUE;
}
BOOL GDM360Command::Exit()
{
	if(m_COMPort.Close()!=CSP_OK)
	{
		return FALSE;
	}
	return TRUE;
}
BOOL GDM360Command::GetVoltage(double& dTotalVoltage,int ntimes/*=3*/)
{
#define MAX_CURRENT 1
#define MIN_CURRENT -1
	double  dVoltage = 0;
	int nCnt = 3;

	dTotalVoltage = 0;
	::PurgeComm(m_COMPort.m_hPort, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR);

	for (int i = 0; i < ntimes; i++)
	{
		dVoltage = 0;
		nCnt = 3;
		do 
		{
			if (ReadComPort(dVoltage) == TRUE)
			{
				m_strLog.Format(L"%d:%4.2f",i, dVoltage);
				WriteLogEX(L"GDM360:GetVoltage", m_strLog);
			}
			if (dVoltage < 1)
			{
				break;
			}
			Sleep(500);
			nCnt--;
		} while (nCnt > 0);

		if (dVoltage == 0)
		{
			return FALSE;
		} 
		else
		{
			dTotalVoltage += dVoltage;
		}
	}
	
	// Getting the voltage value from COM
	dTotalVoltage /= ntimes;
	if (dTotalVoltage == 0.0)
	{
		return FALSE;
	} 
	else
	{
		return TRUE;
	}
}

BOOL GDM360Command::ReadComPort(double& dValue)
{
	DWORD dwBytes;	
	BYTE bBuff[GDM_RCV_DATA_LEN];
	BYTE reg_value[GDM_PAS_DATA_LEN];
	int nRxDataCount=0;
	int nCnt=5;
	BOOL bfRead= FALSE;
	dValue=0;
	do 
	{	
RECEIVE:
		ZeroMemory(bBuff,GDM_RCV_DATA_LEN);
		ZeroMemory(reg_value,GDM_PAS_DATA_LEN);
		m_strLog.Format(L"");
		if(m_COMPort.Read((BYTE*)&bBuff, GDM_RCV_DATA_LEN, &dwBytes)==CSP_OK)
		{
			nRxDataCount = (int)dwBytes;			
			//for (int i=0;i<GDM_RCV_DATA_LEN;i++)
			//{
			//	m_strLog+=bBuff[i];
			//}
			//m_strLog+=L"\n";
			//WriteLogEX(L"GDM360:ReadComPort-1",m_strLog);
			//TRACE(m_strLog);
			if (nRxDataCount>0)
			{	
				bfRead = TRUE;
				for (int i=0;i<nRxDataCount;i++)
				{
					if((bBuff[i]==43) || (bBuff[i]==45))
					{
						for (int z=0;z<GDM_PAS_DATA_LEN;z++)
						{
							reg_value[z] = bBuff[i+z];
							//m_strLog += reg_value[z];
						}
						//m_strLog+=L"\n";
						//WriteLogEX(L"GDM360:ReadComPort-2",m_strLog);
						//TRACE(m_strLog);
						if (GetMeterNum()==DARK_CURRENT_METER)
						{
							if ((reg_value[1]-48)>0)//穞筿瑈硄盽常琌0.xxx,┮材狦ъ0计穝ъ计
							{
								Sleep(50);
								nCnt--;
								goto RECEIVE;
							}
						}

						dValue=(double)(reg_value[1]-48)*1000+(double)(reg_value[2]-48)*100+(double)(reg_value[3]-48)*10+(double)(reg_value[4]-48);//筿计
						if(reg_value[6]==49)//筿陪ボ计翴竚
						{
							dValue/=1000;
						}
						else if(reg_value[6]==50)
						{
							dValue/=100;
						}
						else if(reg_value[6]==52)
						{
							dValue/=10;
						}
						if ((dValue<dMinValue)||(dMaxValue<dValue))
						{
							Sleep(50);
							nCnt--;
							goto RECEIVE;
						}
						if (reg_value[0]==45)
						{
							dValue=-dValue;//璽腹
						}
						return TRUE;
					}
				}
			}
			else
			{
				dValue=0;
				bfRead = FALSE;
			}
		}
		Sleep(1000);
		nCnt--;
	} while (nCnt>0);
	return FALSE;
}

#define LOG_PATH _T("Factory.log");
BOOL GDM360Command::WriteLogEX(CString strState,CString strCommend)
{
	CTime m_time;
	HANDLE m_hLogFile=INVALID_HANDLE_VALUE;
	TCHAR m_tchFilePath[1024];
	CString strFileName;
	CString strFilePath;
	CString strData;
	int m_iPos1,m_iPos2;
	int iLen=0;
	DWORD dwRet=0;
	DWORD dwByte=0;
	char* buffer;
	BOOL bRet=FALSE;

	//For set file pointer
	LONG m_lLow,m_lHigh;
	m_lLow=0;
	m_lHigh=0;

	m_iPos1=m_iPos2=0;
	DWORD dwLength;
	dwLength=sizeof(m_tchFilePath)/sizeof(TCHAR);
	memset(m_tchFilePath,0,sizeof(m_tchFilePath));

	//Get File name
	dwRet=::GetModuleFileName(NULL,m_tchFilePath,dwLength);
	if(dwRet==0)
	{
		dwRet=GetLastError();
		TRACE(_T("Get Module File Name fail"));
		return false;
	}
	strFilePath.Format(_T("%s"),m_tchFilePath);
	m_iPos1=strFilePath.ReverseFind('\\');
	m_iPos1++;
	m_iPos2=strFilePath.ReverseFind('.');
	strFileName=strFilePath.Mid(m_iPos1,m_iPos2-m_iPos1);

	//Get Time
	m_time=CTime::GetCurrentTime();

	//Open File//
	strFilePath=LOG_PATH;
	m_hLogFile=CreateFile(strFilePath,GENERIC_WRITE,
		FILE_SHARE_WRITE
		, NULL, OPEN_ALWAYS,
		/*FILE_ATTRIBUTE_NORMAL*/FILE_ATTRIBUTE_TEMPORARY
		, NULL );
	if(m_hLogFile==INVALID_HANDLE_VALUE)
	{
		TRACE(_T("File open fail"));
		return false;
	}


	//Set File point to End of File
	dwRet=SetFilePointer(m_hLogFile,m_lLow,&m_lHigh,FILE_END);
	if(dwRet==INVALID_SET_FILE_POINTER)
	{
    CloseHandle(m_hLogFile);
		TRACE(_T("Set File Pointer fail"));
		return false;
	}

	//Write File//
	strData.Format(_T("===%s===,%s,%02d/%02d %02d:%02d:%02d,[[%s]]\r\n"),strFileName,strState,
		m_time.GetMonth(),m_time.GetDay(),m_time.GetHour(),m_time.GetMinute(),
		m_time.GetSecond(),strCommend);

	iLen = WideCharToMultiByte ( CP_ACP, NULL, strData, strData.GetLength(), NULL, 0, "?", &bRet );

	buffer=(char*)malloc(iLen*sizeof(char));

	//Translate CString to char//
	iLen = WideCharToMultiByte ( CP_ACP, NULL, strData, strData.GetLength(), buffer,iLen, NULL, FALSE );

	bRet = ::WriteFile(
		m_hLogFile,
		buffer,
		iLen,
		&dwByte,
		NULL);
	if(!bRet)
	{
		TRACE(_T("Write File Fail\n"));
	}
	//Close File//
	CloseHandle(m_hLogFile);
	free(buffer);

	return false;
}

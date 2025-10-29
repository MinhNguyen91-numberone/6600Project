
#pragma once
#define LOG_PATH _T("Factory.log");
//#define LOG_PATH _T("\\DataFlashDisk\\Factory.log");
inline BOOL WriteLogEX(CString strState,CString strCommend)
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
			TRACE(_T("Set File Pointer fail"));
			return false;
	}
	
	//Write File//
	strData.Format(_T("===%s===,%s,%02d/%02d %02d:%02d:%02d,[[%s]]\r\n"),strFileName,strState,
		m_time.GetMonth(),m_time.GetDay(),m_time.GetHour(),m_time.GetMinute(),
		m_time.GetSecond(),strCommend);

	iLen = WideCharToMultiByte ( CP_ACP, NULL, strData, strData.GetLength(), NULL,  0, "?", &bRet );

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



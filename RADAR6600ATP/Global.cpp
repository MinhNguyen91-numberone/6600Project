#include "stdafx.h"
#include "Global.h"




CGlobal::CGlobal()
{
}

CGlobal::~CGlobal()
{
}



/************************************************************
		Function:
				DWORD CGlobal::SwapDWord ( DWORD uDWord )

		Defined in:
				GPSReceiver.h

		Parameters:
				[in]	uWord:要做轉換的資料
			
		Return:
				轉換好的值	

		Description:
				Transformation Little Indian between Big Indian	  

******************************************************************/
DWORD CGlobal::SwapDWord ( DWORD uDWord )
{
	BYTE*	uByteIn;
	BYTE*	uByteOut;
	DWORD	uSwapped;

	uSwapped = 0;

	uByteIn	= ( BYTE *) &uDWord;
	uByteOut = ( BYTE *) &uSwapped;

	uByteOut [ 3 ] = uByteIn [ 0 ];
	uByteOut [ 2 ] = uByteIn [ 1 ];
	uByteOut [ 1 ] = uByteIn [ 2 ];
	uByteOut [ 0 ] = uByteIn [ 3 ];

	return uSwapped;
}

/************************************************************
		Function:
			WORD CGlobal::SwapWord ( WORD uWord )

		Defined in:
			GPSReceiver.h

		Parameters:
			[in]	uWord:要做轉換的資料
			
		Return:
			轉換好的值	

		Description:
			 Transformation Little Indian between Big Indian	  

******************************************************************/
WORD CGlobal::SwapWord ( WORD uWord )
{
   return ( WORD )(( uWord >> 8 ) + ( uWord << 8 ));
}

char* CGlobal::GetNextToken(char *lpSentence,char *lpToken)
{
	lpToken[0]='\0';

	if(lpSentence==NULL)	//empty sentence
		return NULL;
	if(lpSentence[0]=='\0')	//end of sentence
		return NULL;
	if(lpSentence[0]==',')	//empty token
	{
		*lpToken = 0;
		return lpSentence+1;
	}

	while(*lpSentence!=',' && *lpSentence!='\0' && *lpSentence!='*')
	{
		*lpToken=*lpSentence;
		lpToken++;
		lpSentence++;
	}
	lpSentence++;		//skip over comma
	*lpToken='\0';
	return lpSentence;
}

BOOL CGlobal::CharToWChar(const char* szSource, WCHAR* szDes, int CodePage)
{
	if (szDes == NULL)
		return 0;
	int iLen = MultiByteToWideChar(CodePage,0,szSource,-1,NULL,0);
	if (iLen == 0)
		return 0;

	int result = ::MultiByteToWideChar(CodePage, 0, szSource, -1,
		szDes, iLen);
	ASSERT(szDes == NULL || result <= (int)iLen);
	if (result > 0)
		szDes[result-1] = 0;
	return result;
}

BOOL CGlobal::WCharToChar(const WCHAR* szSource, char* szDes)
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

BOOL CGlobal::GetAppPath(TCHAR* szAPPPath)
{
	TCHAR szFilePath[MAX_PATH];
	memset(szFilePath, 0, sizeof(szFilePath));

	if(!GetModuleFileName( NULL, szFilePath, MAX_PATH ))
	{
		return FALSE;
	}

	for (int iCharIndex = (int) (_tcslen(szFilePath)-1); iCharIndex >= 0; iCharIndex--)
	{
		if(szFilePath[iCharIndex] == '\\')
		{
			_tcsncpy(szAPPPath, szFilePath, iCharIndex+1 );
			break;
		}
	}
	return TRUE;
}
/*
void CGlobal::GetVersionString(CString& strVersion)
{
	WORD wMajor =0;
	WORD wMinor =0;
	WORD wRelease =0;
	WORD wBuilt =0;
	CGlobal::GetVersion(&wMajor, &wMinor, &wRelease, &wBuilt);
	strVersion.Format(_T("V %d.%d.%d.%d"), wMajor,wMinor,wRelease,wBuilt);
}

BOOL CGlobal::GetVersion(WORD* pwMaj, WORD* pwMinor, WORD* pwRelease, WORD* pwBuilt)
{
	VS_FIXEDFILEINFO *fixed_file_info;
	UINT uLen = 0;
	DWORD dwHandel = 0;
	TCHAR szFilePath[MAX_PATH];
	memset(szFilePath, 0, sizeof(szFilePath));
	DWORD dwResourceSize = 0;
	BYTE* pucBuff = NULL; 
	if(GetModuleFileName( NULL, szFilePath, MAX_PATH ))
	{
		dwResourceSize = GetFileVersionInfoSize(szFilePath, &dwHandel);

		if(dwResourceSize)
		{
			pucBuff = new BYTE [dwResourceSize];
			if(pucBuff)
			{
				if(GetFileVersionInfoW(szFilePath, 0, dwResourceSize, pucBuff))
				{
					if(VerQueryValueW(pucBuff, TEXT("\\"), (LPVOID*) &fixed_file_info, &uLen))
					{
						*pwMaj = HIWORD(fixed_file_info->dwFileVersionMS);
						*pwMinor = LOWORD(fixed_file_info->dwFileVersionMS);
						*pwRelease = HIWORD(fixed_file_info->dwFileVersionLS);
						*pwBuilt = LOWORD(fixed_file_info->dwFileVersionLS);
						delete [] pucBuff;
						return TRUE;
					}
				}
			}
		}
	}
	return FALSE;
}*/

void CGlobal::FindUSBPort(CComboBox& ComboBoxBox) 
{
	HKEY hKey;
	long ret;
	int i = 0;
	DWORD dwNSize;
	TCHAR szName[MAX_PATH], sSubKey1[MAX_PATH];
	unsigned long dwType, dwSize;
	bool bret;
	int iPort=0 ;
	bret = false;
	ret = RegOpenKeyEx(HKEY_LOCAL_MACHINE,_T("HARDWARE\\DEVICEMAP\\SERIALCOMM"),0,KEY_READ  ,&hKey);
	if(ret ==  ERROR_SUCCESS)
	{
		dwNSize = dim(szName);
		memset(szName, 0, sizeof(szName));
		dwSize = dim(sSubKey1);		

		do 
		{

			ret = RegEnumValue (hKey, i, szName, &dwNSize, NULL, NULL, 0, NULL);
			dwNSize = dim(szName);
			dwSize = dim(sSubKey1);	
			if(ret == ERROR_SUCCESS)
			{
				ret = RegQueryValueEx(hKey,szName,NULL,&dwType,(LPBYTE)&(sSubKey1),&dwSize);
				i++;
				ComboBoxBox.AddString(sSubKey1);
			}

		} while(ret == ERROR_SUCCESS);


	}
	ComboBoxBox.SetCurSel(0);
	RegCloseKey(hKey);
}

int CGlobal::FindUSBPort() 
{
	HKEY hKey;
	long ret;
	int i = 0;
	DWORD dwNSize;
	TCHAR szName[MAX_PATH], sSubKey1[MAX_PATH];
	TCHAR wszPort[4]={0};
	unsigned long dwType, dwSize;
	bool bret;
	int iPort=0 ;
	bret = false;
	ret = RegOpenKeyEx(HKEY_LOCAL_MACHINE,_T("HARDWARE\\DEVICEMAP\\SERIALCOMM"),0,KEY_READ  ,&hKey);
	if(ret ==  ERROR_SUCCESS)
	{
		dwNSize = dim(szName);
		memset(szName, 0, sizeof(szName));
		dwSize = dim(sSubKey1);		

		do 
		{

			ret = RegEnumValue (hKey, i, szName, &dwNSize, NULL, NULL, 0, NULL);
			dwNSize = dim(szName);
			dwSize = dim(sSubKey1);	
			if(ret == ERROR_SUCCESS)
			{
				ret = RegQueryValueEx(hKey,szName,NULL,&dwType,(LPBYTE)&(sSubKey1),&dwSize);
				i++;
				if (_tcsstr(szName, _T("ProlificSerial")) )
				{
					_tcsncpy(wszPort, sSubKey1+3, _tcslen(sSubKey1)-3);
					iPort = _ttoi(wszPort);
				}
			}

		} while(ret == ERROR_SUCCESS);


	}

	RegCloseKey(hKey);
	return iPort;
}


void  CGlobal::GetDateTimeString(TCHAR* wszDataTimeString, DWORD dwUNIXTime) 
{
	CTime timeForUnixTimeStamp(dwUNIXTime); 
	tm stTM;
	timeForUnixTimeStamp.GetLocalTm(&stTM);
	size_t aa = wcsftime(wszDataTimeString, MAX_DATETIME_LEN, _T("%Y-%m-%d  %H:%M:%S"), &stTM);
}

void  CGlobal::GetDateTimeString(char* szDataTimeString, DWORD dwUNIXTime) 
{
	CTime timeForUnixTimeStamp(dwUNIXTime); 
	tm stTM;
	timeForUnixTimeStamp.GetLocalTm(&stTM);
	size_t aa = strftime(szDataTimeString, MAX_DATETIME_LEN, "%Y-%m-%d  %H:%M:%S", &stTM);
}



void CGlobal::CreateProg(TCHAR* wszProgram)
{
	STARTUPINFO si;
	PROCESS_INFORMATION pi;
	ZeroMemory( &si, sizeof(si) );
	si.cb = sizeof(si);
	ZeroMemory( &pi, sizeof(pi) );
	// Start the child process. 
	if(CreateProcess(wszProgram,   // No module name (use command line)
		0,// Command line
		NULL,           // Process handle not inheritable
		NULL,           // Thread handle not inheritable
		FALSE,          // Set handle inheritance to FALSE
		0,              // No creation flags
		NULL,           // Use parent's environment block
		NULL,           // Use parent's starting directory 
		&si,            // Pointer to STARTUPINFO structure
		&pi )           // Pointer to PROCESS_INFORMATION structure
		) 
	{
		int ii=2;
	}
	DWORD dwErr = GetLastError();
}

void CGlobal::MfcProcessMessage()
{
	MSG msg;

	if (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
	{
		::TranslateMessage(&msg);
		::DispatchMessage(&msg);
	}
}
void CGlobal::MfcWaitMSec(int msec)
{
	LONGLONG llStart, llNow;

	llStart = ::GetTickCount64();
	llNow = llStart;
	do {
		MfcProcessMessage();
		Sleep(10);
		llNow = ::GetTickCount64();
	} while ((llNow - llStart) < (msec + 1));
}

void CGlobal::MfcWait10MSec(int i10ms)
{
	for (int i = 0; i < i10ms; i++)
	{
		Sleep(10);
		MfcProcessMessage();
	}
}
void CGlobal::MouseMove(int x, int y)
{
	double fScreenWidth = ::GetSystemMetrics(SM_CXSCREEN) - 1;
	double fScreenHeight = ::GetSystemMetrics(SM_CYSCREEN) - 1;
	double fx = x*(65535.0f / fScreenWidth);
	double fy = y*(65535.0f / fScreenHeight);
	INPUT  Input = { 0 };
	Input.type = INPUT_MOUSE;
	Input.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
	Input.mi.dx = (LONG)fx;
	Input.mi.dy = (LONG)fy;
	::SendInput(1, &Input, sizeof(INPUT));
}

void CGlobal::LeftClick()
{
	INPUT    Input = { 0 };

	Input.type = INPUT_MOUSE;
	Input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
	::SendInput(1, &Input, sizeof(INPUT));

	::ZeroMemory(&Input, sizeof(INPUT));
	Input.type = INPUT_MOUSE;
	Input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
	::SendInput(1, &Input, sizeof(INPUT));
}


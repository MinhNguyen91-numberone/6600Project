#ifndef __GOBAL_H__
#define __GOBAL_H__
#include <afxstr.h>
#include <winver.h>
#include<map>
#define RADIANS_PER_DEGREE		 (PI / 180.0)
#define DEGREES_PER_RADIAN		 (180.0 / PI )
#define PI						 3.1415926535897932384626433832795

#define IMPOSSIBLE_VALUE		 -1
#define	READ_BUF_SIZE			 256
#define	PARSE_BUF_SIZE			 1024*4
#define	CIRCULAR_QUEUE_BUF_SIZE  256
#define READ_INTERVAL_TIMEOUT	 0 
#define READ_MULTIPLIER			 0
#define	READ_CONSTANT			 100
#define WRITE_MULTIPLIER		 0
#define	WRITE_CONSTANT			 1000

#define	CMD_BUF_SIZE			 256							  


#define dim(x)					 sizeof(x)/ sizeof(x[0]);    




#define	NMEA_HEADER1			 '$'
#define	NMEA_HEADER2			 'G'
#define	NMEA_HEADER3			 'P'
#define	NMEA_HEADER4			 'S'
#define	NMEA_TAILER1			 0x0D
#define	NMEA_TAILER2			 0x0A
#define	NMEA_HEADER_LEN			 7
#define	THREAD_TREMINATE_TIMEOUT 2000
#define NOTFOUND				 -10 
#define  BACKWARD				 0
#define  FORWARD				 1
#define FOUND                    1
#define HEADER_NOTFOUND          -9
#define TAILER_NOTFOUND          -8
/* CBR_2400
#define NOPARITY            0
#define ODDPARITY           1
#define EVENPARITY          2
#define MARKPARITY          3
#define SPACEPARITY         4
*/

typedef enum tagErrorCode
{
	SUCCESS				=	0,
	POINTER_INVALID,
	QUEUE_FULL			,
	QUEUE_EMPTY        ,
	CRC_ERROR,
	EXCEED_BOUNDARY,
	PARAM_INVALID ,
	PAYLOAD_ERROR,
	HEADER_ERROR,
	TAILER_ERROR,
	SEARCH_OK =1,
	SEARCH_FAILED =0,
} ErrorCode;


typedef enum tagProtocol
{
	UNKNOWN				=	0,
	SIRF				=	1,
	NMEA				=	2,
	RDS					=	3,
	TMC			        =	4	
} Protocol;
typedef struct
{
	int iFileID;
	int iFileSize;
}SFileInfo,*pSFileInfo;
class CGlobal
{
public:
	enum
	{
		UTF16 = CP_ACP,
		UTF8 = CP_UTF8,
		MAX_DATETIME_LEN =32

	};
	CGlobal();
	~CGlobal();
	static WORD  SwapWord ( WORD uWord );
	static DWORD SwapDWord ( DWORD uDWord );
	static char*  GetNextToken(char *lpSentence,char *lpToken);
	static BOOL  CharToWChar(const char* szSource, WCHAR* szDes, int CodePage =CP_ACP);
	static BOOL  WCharToChar(const WCHAR* szSource, char* szDes);
	static BOOL	 GetAppPath(TCHAR* szAPPPath);
	//static BOOL GetVersion(WORD* pwMaj, WORD* pwMinor, WORD* pwRelease, WORD* pwBuilt);
	static int FindUSBPort() ;
	static void  GetDateTimeString(TCHAR* wszDataTimeString, DWORD dwUNIXTime); 
	static void  GetDateTimeString(char* szDataTimeString, DWORD dwUNIXTime) ;

	static void  FindUSBPort(CComboBox& ComboBoxBox) ;
	//static void GetVersionString(CString& strVersion);
	static void CreateProg(TCHAR* wszProgram);
	static void  MfcProcessMessage();
	static void  MfcWaitMSec(int msec);
	static void  MfcWait10MSec(int i10ms);
	static void MouseMove(int x, int y);
	static void LeftClick(void);
};



typedef CString CustomErrorCode;

inline const std::map<CString, CustomErrorCode> errorMap = {
	{L"Please check if the ECU is not working properly", L"CANTESTERRORKAKAKAKAK"},
	{L"Invalid pointer", L"POINTER_INVALID"},
	{L"Queue is full", L"QUEUE_FULL"}
	// ... other mappings ...
};

inline const std::map<CustomErrorCode, CString> reverseErrorMap = [] {
	std::map<CustomErrorCode, CString> reverseMap;
	for (const auto& entry : errorMap) {
		reverseMap[entry.second] = entry.first;
	}
	return reverseMap;
}();

inline CustomErrorCode GetCustomErrorCode(const CString& errorMessage)
{
	auto it = errorMap.find(errorMessage);
	if (it != errorMap.end())
	{
		return it->second;
	}
	// Return a default custom error code if the error message is not found
	return L"UNKNOWN_ERROR_CODE";
}
inline CString GetErrorMessage(const CustomErrorCode& errorCode)
{
	auto it = reverseErrorMap.find(errorCode);
	if (it != reverseErrorMap.end())
	{
		return it->second;
	}
	// Return a default error message if the custom error code is not found
	return L"UNKNOWN_ERROR_MESSAGE";
}
inline CString GetMatchingErrorMessage(const CString& errorMessage)
{
	for (const auto& entry : errorMap) {
		const CustomErrorCode& errorCode = entry.second;
		if (errorMessage.Find(errorCode) != -1) {
			return entry.first;
		}
	}
	// Return a default error message if no match is found
	return L"UNKNOWN_ERROR_MESSAGE";
}
//7
#endif
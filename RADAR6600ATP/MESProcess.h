#ifndef _MES_PROCESS_H_
#define _MES_PROCESS_H_
#include "TGSConnection.h"
class CMESProcess
{
public:
	enum{
		CMD_1 =1,
		CMD_2 =2,
		CMD_3 =3,
		CMD_5 =5,
		MES_CHECK_EMP =1,
		MES_CHECK_SN  ,
		MES_SEND_RESULT  ,
		MES_SEND_RESULT_DATA
	};

	CMESProcess();
	~CMESProcess();
	int CheckEmpNO(WCHAR* wszEmpNO, WCHAR* wszStation,WCHAR** wszNGACK);
	int CheckSNNO(WCHAR* wszSN, WCHAR** wszNGACK);  
	int SendResult(char* szRes, WCHAR** szNGACK, char* szCSN = NULL);
	int SendResultData(char* szResultData,  WCHAR** szNGACK);
	bool CreateReslut(char* szRes);
	bool CreateResultData(char* szResultData);
	//int CheckEmpNO_ASCII(char* szEmpNO, char* szStation,char** szNGACK);  
	//int CheckSNNO_ASCII(char* szSN, char** szNGACK);
	int SendResultData_ASCII(char* szResultData,  char** szNGACK);
	//int SendResult_ASCII(char* szRes, char** szNGACK, char* szCSN = NULL);
	int SendResult(BOOL bRes, WCHAR** szNGACK, char* szCSN = NULL) ;
	void Init();
	void Exit();

protected:
	CTGSConnection m_TGSConn;
	char m_szStationName[64];
	char m_szSN[64];
	char m_szCSN[64];
	char m_szEmpNO[64];
	char m_szResult[512];
	char m_szResultData[512];
};
#endif
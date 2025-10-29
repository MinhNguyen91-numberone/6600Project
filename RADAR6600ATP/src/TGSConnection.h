#ifndef _TGS_CONNECTION_H_
#define _TGS_CONNECTION_H_

typedef bool (__stdcall *SendDataFunnc)(int,char*,int*);
typedef bool  (__stdcall *OpenConnFunc)(void);
typedef bool ( __stdcall *CloseConnFunc)(void);

enum{
	MAX_CHAR =1024,
	ACK_NULL =2,
	ACK_OK = 1,
	ACK_NG =0,
	ERR_PARAM= 3,
	ERR_CMD =4
};

class CTGSConnection 
{
public:
	
	CTGSConnection();
	~CTGSConnection(); 
	bool OpenConnection();
	void CloseConnection();
	bool SendData(int iCmdID, char* pData);
	int GetACKMsg(WCHAR** pData);
	int GetACKMsg_ASCII(char** pData);
	static BOOL CharToWChar(const char* szSource, WCHAR* szDes);
	static BOOL WCharToChar(const WCHAR* szSource, char* szDes);
	inline bool IfLoadDLLOK(){return m_bLoadDLLOK;}
	inline BOOL GetConnectStatus(){return m_bConnected;};
private:
	HINSTANCE						m_hInstLibrary;
	SendDataFunnc				m_SendDataFunnc;
	OpenConnFunc				m_OpenConnFunc;
    CloseConnFunc				m_CloseConnFunc ;
	char									m_cData[MAX_CHAR];
	WCHAR								m_wszData[MAX_CHAR];
	int										m_iLen;
	int										m_bConnected;
	bool                                    m_bLoadDLLOK;
	BOOL LoadDLL(void);
	void ReleaseDLL(void);
};

#endif
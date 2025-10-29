#pragma once
#include <afx.h>
#include <afxmt.h>
#include "stdafx.h"

#include "SerialMCUCommunicatorCSP.h"

class PC2ESP32 :public SerialMCUCommunicatorCSP
{
public:
	bool CommandToBoard(CString& strID, const CString& command, const CString& response, const int& sentTimeWait, const int& recieveTimeWait, const int& retryTime) override;
	BOOL ReqBON();
	BOOL ReqBOFF();
};


#ifndef __WIN_DEBUG_BUFFER_H__
#define __WIN_DEBUG_BUFFER_H__

#include <windows.h>
#include <atlbase.h>
#include <atlstr.h>

#define NUM_COMM_BUFFER       (40)

class CWinDebugMonitor
{
private:
    enum {
        TIMEOUT_WIN_DEBUG    =    100,
    };

    struct dbwin_buffer
    {
        DWORD   dwProcessId;
        char    data[4096-sizeof(DWORD)];
    };

private:
    HANDLE m_hDBWinMutex;
    HANDLE m_hDBMonBuffer;
    HANDLE m_hEventBufferReady;
    HANDLE m_hEventDataReady;

    DWORD m_dwMsgId;
    HANDLE m_hWinDebugMonitorThread;
    BOOL m_bWinDebugMonStopped;
    struct dbwin_buffer *m_pDBBuffer;
    
private:
    DWORD Initialize();
    void Unintialize();
    DWORD WinDebugMonitorProcess();
    static DWORD WINAPI WinDebugMonitorThread(void *pData);

public:
    HWND m_hUI;
    dbwin_buffer m_CommBuf[NUM_COMM_BUFFER]; //for communicate with main window
    int m_IndexCommBuf;
    CWinDebugMonitor(HWND hwnd , DWORD MsgId);
    ~CWinDebugMonitor();

public:
    void OutputWinDebugString(const TCHAR *str) {_tprintf(_T("%s"), str);};
};

#endif
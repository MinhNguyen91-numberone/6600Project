#pragma once
#include <mutex>
class Logger {
public:
    Logger() : isOpen(false) {}

    void SetLogFolder(const CString& logFolder);
    void SetLogFileName(const CString& logFileName);
    bool OpenLogFile();
    void Log(const CString& logMessage);
    bool CloseLogFile();

private:
    CFile logFile;
    CString logFileName;
    CString logFolder;
    bool isOpen;
    std::mutex logMutex;
};


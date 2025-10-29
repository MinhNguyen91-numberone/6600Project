#include "stdafx.h"
#include "Logger.h"
#include "Global.h"
  // Add this include for std::mutex


#define RD_LOG_MODE
void Logger::SetLogFolder(const CString& logFolder)
{

	this->logFolder = logFolder;
}

void Logger::SetLogFileName(const CString& logFileName)
{
	this->logFileName = logFileName;
}

bool Logger::OpenLogFile()
{
	if (isOpen) {
		// Log file is already open
		return false;
	}

	CString fullLogFilePath = logFolder + _T("/") + logFileName;
	// Create the log folder if it doesn't exist
	if (!PathIsDirectory(logFolder)) {
		if (!CreateDirectory(logFolder, NULL)) {
			AfxMessageBox(_T("Failed to create log folder!"));
			// Handle error appropriately
			return false;
		}
	}

	//if (!logFile.Open(fullLogFilePath, CFile::modeCreate | CFile::modeWrite | CFile::modeNoTruncate | CFile::shareDenyWrite)) {
	//    AfxMessageBox(_T("Failed to open log file!"));
	//    // Handle error appropriately
	//    return false;
	//}
	/* CString header = _T("Logging started for: ") + fullLogFilePath + _T("\r\n");
	 logFile.Write(header, header.GetLength() * sizeof(TCHAR));*/

	CFileException file_exception;
	if (!logFile.Open(fullLogFilePath, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive | CFile::modeNoTruncate, &file_exception))
	{
		CString strErrorMessage;
		strErrorMessage.Format(L"Open log file [%s] fail: [%d]", fullLogFilePath, file_exception.m_cause);
		AfxMessageBox(strErrorMessage);
		return false;
	}
	logFile.SeekToEnd();
	isOpen = true;
	return true;
}

void Logger::Log(const CString& strLogMessage)
{
	// Ensure thread-safe access to individual Logger instances
	std::lock_guard<std::mutex> lock(logMutex);

	CString logMessage= strLogMessage;
#ifdef RD_LOG_MODE
	CString matchingErrorMessage = GetMatchingErrorMessage(strLogMessage); 
	if (matchingErrorMessage != L"UNKNOWN_ERROR_MESSAGE") {
		logMessage = matchingErrorMessage;

	}
#endif

	if (isOpen) {
		CTime currentTime = CTime::GetCurrentTime();
		CString strLogLine;
		strLogLine.Format(L"[%04d%02d%02d %02d:%02d:%02d]", currentTime.GetYear(), currentTime.GetMonth(), currentTime.GetDay(), currentTime.GetHour(), currentTime.GetMinute(), currentTime.GetSecond());
		strLogLine += logMessage + L"\n";
		//logFile.Write(strLogLine, strLogLine.GetLength() * sizeof(TCHAR));

		/*CSingleLock singleLock(&m_CriticalSection);
		singleLock.Lock();*/
		if (logFile.m_hFile != CFile::hFileNull)
		{
			logFile.Write(strLogLine.GetBuffer(), strLogLine.GetLength() << 1);
			strLogLine.ReleaseBuffer();  // Release the buffer
			logFile.Flush();
		}
		if (logFile.m_hFile == CFile::hFileNull)
		{
			// Handle the case where the file is not open
			return;
		}
	}

}

bool Logger::CloseLogFile()
{
	if (isOpen) {
		logFile.Close();
		isOpen = false;
		return true;
	}
	return false; // Log file was not open
}

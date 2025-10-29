#include "stdafx.h"
#include "ForseToEndDSlite.h"
#include <tlhelp32.h>


//void ForseToEndDSlite::terminateProcessesByName(const std::wstring& processName)
//{
//    PROCESSENTRY32 entry;
//    entry.dwSize = sizeof(PROCESSENTRY32);
//    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
//
//    if (Process32First(snapshot, &entry)) {
//        do {
//            // Check if the process name matches (include ".exe" in the comparison)
//            if (_wcsicmp(entry.szExeFile, processName.c_str()) == 0) {
//                HANDLE processHandle = OpenProcess(PROCESS_TERMINATE, FALSE, entry.th32ProcessID);
//                if (processHandle != NULL) {
//                    TerminateProcess(processHandle, 0);
//                    CloseHandle(processHandle);
//                    std::wcout << L"Terminated process: " << entry.szExeFile << std::endl;
//                }
//            }
//        } while (Process32Next(snapshot, &entry));
//    }
//
//    CloseHandle(snapshot);
//}

void ForseToEndDSlite::terminateProcessesByName(const std::wstring& processName)
{
    PROCESSENTRY32 entry;
    entry.dwSize = sizeof(PROCESSENTRY32);
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    if (Process32First(snapshot, &entry)) {
        do {
            // Check if the process name matches (include ".exe" in the comparison)
            if (_wcsicmp(entry.szExeFile, processName.c_str()) == 0) {
                HANDLE processHandle = OpenProcess(PROCESS_TERMINATE, FALSE, entry.th32ProcessID);
                if (processHandle != NULL) {
                    TerminateProcess(processHandle, 0);
                    CloseHandle(processHandle);
                    std::wcout << L"Terminated process: " << entry.szExeFile << std::endl;
                }
            }
        } while (Process32Next(snapshot, &entry));
    }
    CloseHandle(snapshot);
}



//C:\Users\Minh.Nguyen\Desktop\RadarATPTest1\RADAR_FW1\uniflash_windows_64\ccs_base\DebugServer\bin\DSlite1.exe flash -c C:\Users\Minh.Nguyen\Desktop\RadarATPTest1\RADAR_FW1\awr1642.ccxml -l C:\Users\Minh.Nguyen\Desktop\RadarATPTest1\RADAR_FW1\TI_COM11.txt -t 150 -s VerifyAfterProgramLoad=2 -n 1 -e -f C:\Users\Minh.Nguyen\Desktop\RadarATPTest1\RADAR_FW1\20231025_095527_SKU_8200_4608_4342.bin,1
//void ForseToEndDSlite::terminateProcessesByName(const std::wstring& parentProcessName)
//{
//    PROCESSENTRY32 entry;
//    entry.dwSize = sizeof(PROCESSENTRY32);
//    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
//
//    if (Process32First(snapshot, &entry)) {
//        do {
//            if (_wcsicmp(entry.szExeFile, parentProcessName.c_str()) == 0) {
//                // Check if the process name matches the parent process
//                HANDLE parentProcessHandle = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, entry.th32ProcessID);
//                if (parentProcessHandle != NULL) {
//                    std::wcout << L"Found parent process: " << entry.szExeFile << std::endl;
//
//                    // Enumerate child processes
//                    PROCESSENTRY32 childEntry;
//                    childEntry.dwSize = sizeof(PROCESSENTRY32);
//                    HANDLE childSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
//
//                    if (Process32First(childSnapshot, &childEntry)) {
//                        do {
//                            if (childEntry.th32ParentProcessID == entry.th32ProcessID) {
//                                std::wcout << L"Found child process: " << childEntry.szExeFile << std::endl;
//
//                                // Terminate the child process
//                                HANDLE childProcessHandle = OpenProcess(PROCESS_TERMINATE, FALSE, childEntry.th32ProcessID);
//                                if (childProcessHandle != NULL) {
//                                    TerminateProcess(childProcessHandle, 0);
//                                    CloseHandle(childProcessHandle);
//                                    std::wcout << L"Terminated child process: " << childEntry.szExeFile << std::endl;
//                                }
//                            }
//                        } while (Process32Next(childSnapshot, &childEntry));
//                    }
//
//                    CloseHandle(childSnapshot);
//                    CloseHandle(parentProcessHandle);
//                }
//            }
//        } while (Process32Next(snapshot, &entry));
//    }
//
//    CloseHandle(snapshot);
//}

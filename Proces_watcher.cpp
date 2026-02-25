#include <iostream>
#include <windows.h>
#include <tlhelp32.h> 
#include <string>

int main() {
    // 1. Take a snapshot of all running processes
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    if (hSnap == INVALID_HANDLE_VALUE) return 1;

    PROCESSENTRY32 entry;
    entry.dwSize = sizeof(PROCESSENTRY32);

    // 2. Get the first process
    if (Process32First(hSnap, &entry)) {
        std::cout << "--- Currently Running Programs ---" << std::endl;

        // 3. Loop through all others
        do {
            std::wcout << L"Program: " << entry.szExeFile << L" | ID: " << entry.th32ProcessID << std::endl;

        } while (Process32Next(hSnap, &entry));
    }

    CloseHandle(hSnap); 
    system("pause");
    return 0;
}
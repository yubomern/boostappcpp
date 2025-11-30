#pragma once
#include  <Windows.h>
#include <iostream>

void launchProcessProcessed(const char* command)
{

	STARTUPINFOA si;
	PROCESS_INFORMATION pi;

	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);

	// SW_HIDE 
	si.wShowWindow = SW_HIDE;
	si.dwFlags = SW_HIDE | STARTF_USESHOWWINDOW;
	ZeroMemory(&pi, sizeof(pi));

    // Create the process with DETACHED_PROCESS and CREATE_NEW_PROCESS_GROUP flags
    if (!CreateProcessA(NULL,   // No module name (use command line)
        (LPSTR)command,        // Command line
        NULL,                  // Process handle not inheritable
        NULL,                  // Thread handle not inheritable
        FALSE,                 // Set handle inheritance to FALSE
        DETACHED_PROCESS | CREATE_NEW_PROCESS_GROUP, // Creation flags
        NULL,                  // Use parent's environment block
        NULL,                  // Use parent's starting directory 
        &si,                   // Pointer to STARTUPINFO structure
        &pi)                   // Pointer to PROCESS_INFORMATION structure
        ) {
        std::cerr << "CreateProcess failed (" << GetLastError() << ").\n";
        return;
    }

    // Close process and thread handles as soon as they are no longer needed
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

}


int testcomm() {

    launchProcessProcessed("python sender.py");
    std::cout << "exciting  process" << std::endl;
    return std::thread::hardware_concurrency();
}
#include<Windows.h>
#include<stdio.h>
#include "struct.h"


typedef NTSTATUS(WINAPI* fnNtQueryInformationProcess)(
	HANDLE           ProcessHandle,
	PROCESSINFOCLASS ProcessInformationClass,
	PVOID            ProcessInformation,
	ULONG            ProcessInformationLength,
	PULONG           ReturnLength
	);


BOOL IsDebuggerPresent() {

	NTSTATUS STATUS = TRUE;
	fnNtQueryInformationProcess	pNtQueryInformationProcess = NULL;
	DWORD64	dwIsDebuggerPresent = NULL;
	DWORD64	hProcessDebugObject = NULL;

	pNtQueryInformationProcess = (fnNtQueryInformationProcess)GetProcAddress(GetModuleHandle(TEXT("NTDLL.DLL")), "NtQueryInformationProcess");
	if (pNtQueryInformationProcess == NULL) {
		printf("\n\t[!] GetProcAddress Failed With Error : %d \n", GetLastError());
		return FALSE;
	}

	if (STATUS = pNtQueryInformationProcess(GetCurrentProcess(), ProcessDebugPort, &dwIsDebuggerPresent, sizeof(DWORD64), NULL) != 0x00) {
		printf("\n\t[!] NtQueryInformationProcess [1] Failed With Status : 0x%0.8X \n", STATUS);
		return FALSE;
	}

	if (STATUS = pNtQueryInformationProcess(GetCurrentProcess(), ProcessDebugObjectHandle, &hProcessDebugObject, sizeof(DWORD64), NULL) != 0x00 && STATUS != 0xC0000353) {
		printf("\n\t[!] NtQueryInformationProcess [2] Failed With Status : 0x%0.8X \n", STATUS);
		return FALSE;
	}

	if (dwIsDebuggerPresent != NULL || hProcessDebugObject != NULL) {
		return TRUE;
	}

	return FALSE;
}


int main() {

	printf("[#] Press <Enter> To Start ... ");
	getchar();

	if (!IsDebuggerPresent()) {
		printf("[!!] debugger is detected ! kill your self right now");
		return -1; 
	}

	printf("[#] Press <Enter> To Quit ... ");
	getchar();

}
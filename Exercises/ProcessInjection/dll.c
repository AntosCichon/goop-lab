#include <windows.h>

DWORD PID, TID = NULL;
HANDLE hProcess, hThread = NULL;
LPVOID rBuffer = NULL;
HMODULE hKernel32 = NULL;
LPTHREAD_START_ROUTINE loadThis = NULL;

wchar_t dllPath[MAX_PATH] = L"C:\\Users\\antek\\Documents\\Projects\\goop-lab\\Exercises\\ProcessInjection\\msgbox.dll";
size_t dllPathSize = sizeof(dllPath);


int main(int argc, char* argv[]) {

    if (argc != 2) {
        printf("Invalid argument count: %d (expected 2)", argc);
        return EXIT_FAILURE;
    }

    PID = atoi(argv[1]);

    hProcess = OpenProcess(
        PROCESS_ALL_ACCESS,
        NULL,
        PID
    );

    if (hProcess == NULL) {
        printf("OpenProcess for PID %ld failed (%s)", PID, GetLastError());
        return EXIT_FAILURE;
    }

    rBuffer = VirtualAllocEx(
        hProcess,
        NULL,
        dllPathSize,
        (MEM_COMMIT | MEM_RESERVE),
        PAGE_READWRITE
    );

    if (rBuffer == NULL) {
        printf("VirtualAllocEx for PID %ld failed (%s)", PID, GetLastError());
        return EXIT_FAILURE;
    }

    if (!WriteProcessMemory(
        hProcess,
        rBuffer,
        dllPath,
        dllPathSize,
        NULL
    )) {
        printf("WriteProcessMemory for PID %ld failed (%s)", PID, GetLastError());
        return EXIT_FAILURE;
    }

    hKernel32 = GetModuleHandleW(
        L"Kernel32"
    );

    if (hKernel32 == NULL) {
        printf("GetModuleHandle failed (%s)", GetLastError());
        CloseHandle(hProcess);
        return EXIT_FAILURE;
    }

    loadThis = (LPTHREAD_START_ROUTINE)GetProcAddress(hKernel32, "LoadLibraryW");

    if (loadThis == NULL) {
        printf("GetProcAddress failed (%s)", GetLastError());
        CloseHandle(hKernel32);
        return EXIT_FAILURE;
    }

    hThread = CreateRemoteThread(
        hProcess,
        NULL,
        0,
        loadThis,
        rBuffer,
        0,
        &TID
    );

    if (hThread == NULL) {
        printf("CreateRemoteThread for PID %ld failed (%s)", PID, GetLastError());
        CloseHandle(hProcess);
        return EXIT_FAILURE;
    }

    WaitForSingleObject(hThread, INFINITE);

    CloseHandle(hThread);
    CloseHandle(hProcess);

    return EXIT_SUCCESS;
}
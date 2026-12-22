#include <windows.h>
#include <tlhelp32.h>
#include <string.h>

int getIdByName(const char *name) {

    int pid = 0;
    HANDLE hSnapshot = NULL;
    PROCESSENTRY32 pe;
    BOOL hResult;

    hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) return EXIT_FAILURE;

    pe.dwSize = sizeof(PROCESSENTRY32);

    hResult = Process32First(hSnapshot, &pe);

    while (hResult) {
        if (!strcmp(name, pe.szExeFile)) {
            pid = pe.th32ProcessID;
            break;
        }
        hResult = Process32Next(hSnapshot, &pe);
    }

    CloseHandle(hSnapshot);

    return pid;
}

int main (int argc, char* argv[]) {

    if (argc != 2) return EXIT_FAILURE;

    int pid = getIdByName(argv[1]);

    if (!pid) return EXIT_FAILURE;

    printf("Process %s has PID %d", argv[1], pid);

    return EXIT_SUCCESS;
}
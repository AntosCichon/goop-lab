#include <windows.h>

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    switch(fdwReason) {
        case DLL_PROCESS_ATTACH:
            MessageBoxW(
                NULL,
                L"Boop",
                L"Beep",
                MB_OK
            );
            break;
    }

    return TRUE;
}
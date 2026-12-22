#include <windows.h>

int main(void) {

    STARTUPINFOW si = { 0 };
    PROCESS_INFORMATION pi = { 0 };

    do {

        if (CreateProcessW(
            L"C:\\Windows\\notepad.exe",
            NULL,
            NULL,
            NULL,
            FALSE,
            0,
            NULL,
            NULL,
            &si,
            &pi
        )) {
            return EXIT_SUCCESS;
        }

        } while (MessageBoxW(
        NULL,
        L"Failed to open notepad. Retry?",
        L"Operation failed",
        MB_RETRYCANCEL | MB_ICONQUESTION
    ) == 4);

    return EXIT_FAILURE;

    return 0;
}
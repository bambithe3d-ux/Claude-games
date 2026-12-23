#include <stdio.h>
#include <windows.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    (void)hInstance;
    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nCmdShow;

    const int max_files = 5000;
    char temp_dir[MAX_PATH] = {0};
    char target_dir[MAX_PATH] = {0};
    char file_path[MAX_PATH] = {0};

    if (GetTempPathA(MAX_PATH, temp_dir) == 0) return 1;
    snprintf(target_dir, sizeof(target_dir), "%swin10_file_lag", temp_dir);
    CreateDirectoryA(target_dir, NULL);

    for (int i = 1; i <= max_files; i++) {
        snprintf(file_path, sizeof(file_path), "%s\\f_%d.tmp", target_dir, i);
        HANDLE h = CreateFileA(
            file_path,
            GENERIC_WRITE,
            0,
            NULL,
            CREATE_ALWAYS,
            FILE_ATTRIBUTE_TEMPORARY,
            NULL
        );
        if (h != INVALID_HANDLE_VALUE) {
            const char data[] = "lag\r\n";
            DWORD written = 0;
            WriteFile(h, data, sizeof(data) - 1, &written, NULL);
            CloseHandle(h);
        }
    }

    Sleep(5000);

    for (int i = 1; i <= max_files; i++) {
        snprintf(file_path, sizeof(file_path), "%s\\f_%d.tmp", target_dir, i);
        DeleteFileA(file_path);
    }
    RemoveDirectoryA(target_dir);
    return 0;
}

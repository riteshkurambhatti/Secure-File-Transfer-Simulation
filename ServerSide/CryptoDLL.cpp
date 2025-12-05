#include "pch.h"
#include <windows.h>

// Export functions using extern "C" to avoid C++ name mangling
extern "C" __declspec(dllexport) int CaesarEncrypt(const char* input, const char* output, int key) {
    HANDLE hIn = CreateFileA(input, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    HANDLE hOut = CreateFileA(output, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

    if (hIn == INVALID_HANDLE_VALUE || hOut == INVALID_HANDLE_VALUE) return -1;

    char buffer[1024];
    DWORD bytesRead, bytesWritten;
    while (ReadFile(hIn, buffer, sizeof(buffer), &bytesRead, NULL) && bytesRead > 0) {
        for (DWORD i = 0; i < bytesRead; i++) buffer[i] = buffer[i] + key; // Caesar shift
        WriteFile(hOut, buffer, bytesRead, &bytesWritten, NULL);
    }

    CloseHandle(hIn);
    CloseHandle(hOut);
    return 0;
}

extern "C" __declspec(dllexport) int CaesarDecrypt(const char* input, const char* output, int key) {
    return CaesarEncrypt(input, output, -key);
}

extern "C" __declspec(dllexport) int XOREncrypt(const char* input, const char* output, char key) {
    HANDLE hIn = CreateFileA(input, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    HANDLE hOut = CreateFileA(output, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

    if (hIn == INVALID_HANDLE_VALUE || hOut == INVALID_HANDLE_VALUE) return -1;

    char buffer[1024];
    DWORD bytesRead, bytesWritten;
    while (ReadFile(hIn, buffer, sizeof(buffer), &bytesRead, NULL) && bytesRead > 0) {
        for (DWORD i = 0; i < bytesRead; i++) buffer[i] ^= key; // XOR
        WriteFile(hOut, buffer, bytesRead, &bytesWritten, NULL);
    }

    CloseHandle(hIn);
    CloseHandle(hOut);
    return 0;
}

extern "C" __declspec(dllexport) int XORDecrypt(const char* input, const char* output, char key) {
    return XOREncrypt(input, output, key); // XOR is symmetric
}

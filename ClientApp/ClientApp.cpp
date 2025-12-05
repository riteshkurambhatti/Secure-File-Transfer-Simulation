#include <windows.h>
#include <iostream>
#include <string>
#include <cstdlib>  // for atoi

int main() {
    // Load the DLL
    HMODULE hDLL = LoadLibraryA("ServerSide.dll");
    if (!hDLL) {
        std::cout << "Failed to load ServerSide.dll\n";
        return -1;
    }

    // Function pointers
    auto CaesarEncrypt = (int(*)(const char*, const char*, int))GetProcAddress(hDLL, "CaesarEncrypt");
    auto CaesarDecrypt = (int(*)(const char*, const char*, int))GetProcAddress(hDLL, "CaesarDecrypt");
    auto XOREncrypt = (int(*)(const char*, const char*, char))GetProcAddress(hDLL, "XOREncrypt");
    auto XORDecrypt = (int(*)(const char*, const char*, char))GetProcAddress(hDLL, "XORDecrypt");

    if (!CaesarEncrypt || !CaesarDecrypt || !XOREncrypt || !XORDecrypt) {
        std::cout << "Failed to get function addresses from DLL\n";
        FreeLibrary(hDLL);
        return -1;
    }

    // Ask user for inputs instead of command line args
    std::string mode, input, output, keyStr;

    std::cout << "Enter mode (encrypt_caesar / decrypt_caesar / encrypt_xor / decrypt_xor): ";
    std::cin >> mode;

    std::cout << "Enter input file name: ";
    std::cin >> input;

    std::cout << "Enter output file name: ";
    std::cin >> output;

    std::cout << "Enter key (number for Caesar, single char for XOR): ";
    std::cin >> keyStr;

    int result = -1;
    int intKey = atoi(keyStr.c_str());  // for Caesar cipher
    char charKey = keyStr[0];           // first character for XOR cipher

    if (mode == "encrypt_caesar")
        result = CaesarEncrypt(input.c_str(), output.c_str(), intKey);
    else if (mode == "decrypt_caesar")
        result = CaesarDecrypt(input.c_str(), output.c_str(), intKey);
    else if (mode == "encrypt_xor")
        result = XOREncrypt(input.c_str(), output.c_str(), charKey);
    else if (mode == "decrypt_xor")
        result = XORDecrypt(input.c_str(), output.c_str(), charKey);
    else {
        std::cout << "Invalid mode.\n";
    }

    if (result == 0)
        std::cout << "Operation successful!\n";
    else
        std::cout << "Operation failed!\n";

    FreeLibrary(hDLL);
    return 0;
}

# Secure File Transfer Simulation

A Windows-based Secure File Transfer Simulation built using **C**, **Win32 SDK**, and a modular **DLL** for reusable cryptographic logic. The system demonstrates encrypted file transfer using **Caesar Cipher** and **XOR Cipher**, along with Windows file I/O operations for reading, encrypting, transferring, decrypting, and saving files.

---

## 🔹 Features

- Win32-based **C client–server simulation**
- **Custom Caesar & XOR encryption**
- **Crypto DLL** for modular & reusable encryption/decryption
- Windows **file I/O** (open, read, write, close)
- Simulates secure transfer:
  - Client → Encrypt → Send
  - Server → Decrypt → Save

---

## 🔹 Architecture

ClientApp/
├── Reads input file
├── Selects cipher (Caesar/XOR)
├── Calls DLL → Encrypts data
└── Sends encrypted data to server (simulated)

CryptoDLL/
├── encrypt_caesar()
├── decrypt_caesar()
├── encrypt_xor()
└── decrypt_xor()

ServerSide/
├── Receives encrypted data
├── Calls DLL → Decrypts data
└── Writes output file

---

## 🔹 Cryptography

### Caesar Cipher  
Shifts characters by a numeric key (example: key=3 → A→D, B→E).

### XOR Cipher  
Each byte is XORed with a key.  
Symmetric: `decrypt = encrypt` with same key.

Both algorithms are implemented inside the **DLL**, shared by both Client and Server.

---

## 🔹 Build Instructions (Visual Studio)

1. Create three projects:
   - **ClientApp** (Console)
   - **ServerSide** (Console)
   - **CryptoDLL** (Win32 DLL)
2. Place crypto functions inside the DLL project and export them.
3. Link `CryptoDLL.lib` to both ClientApp and ServerSide:
Project → Properties → Linker → Input → Additional Dependencies
4. Ensure `CryptoDLL.dll` is placed next to the executables.
5. Build **DLL first**, then **Client** and **Server**.

---

## 🔹 How to Run

1. **Run Server** → waits for incoming encrypted data  
2. **Run Client**:
- Choose file (`input.txt`)
- Choose cipher (Caesar / XOR)
- Encrypt via DLL
- "Send" to server (local simulation)
3. Server:
- Decrypts received data using the same DLL
- Saves output to `output.txt`
4. Compare `input.txt` and `output.txt`.

---

## 🔹 Author

**Ritesh Kurambhatti**  

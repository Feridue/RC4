# RC4 File Encryptor & Decryptor

A lightweight C++ implementation of the RC4 (Rivest Cipher 4) symmetric stream cipher designed to perform in-place file encryption and decryption on binary and text payloads.

---

## Overview

This project demonstrates the mechanics of the RC4 stream cipher, split into two standalone executables:
* **`encryptor`** (`.exe` / ELF): Reads `file.txt` in binary mode, scrambles the contents using RC4 keystream generation, and writes the encrypted ciphertext back to `file.txt`.
* **`decryptor`** (`.exe` / ELF): Reads the scrambled `file.txt`, generates the exact same RC4 keystream using the shared secret key, and restores the original plaintext in-place.

> **Important**: The programs expect the target file to be named **strictly `file.txt`** and located in the **exact same directory/folder** as the executable.

---

## Features

* **Symmetric In-Place Processing**: Overwrites target files directly without auxiliary temporary files.
* **Pure C++ Standard Library**: No third-party cryptographic dependencies required.
* **Binary Safe**: Handles arbitrary binary structures, printable text, and control characters using `ios::binary`.
* **Cross-Platform**: Standalone binaries available for both Linux (ELF) and Windows (`.exe`).

---

## Technical Details

RC4 operates in two distinct phases:

1. **Key-Scheduling Algorithm (KSA)**:
   * Initializes a fixed 256-byte state array `S` (`S[i] = i` for `0 <= i <= 255`).
   * Shuffles the array across 256 iterations using the modulo key schedule:
     ```text
     j = (j + S[i] + key[i % key_length]) % 256
     swap(S[i], S[j])
     ```

2. **Pseudo-Random Generation Algorithm (PRGA)**:
   * Mutates the state array pointers `i` and `j` on every byte:
     ```text
     i = (i + 1) % 256
     j = (j + S[i]) % 256
     swap(S[i], S[j])
     ```
   * Generates a single keystream byte `K`:
     ```text
     K = S[(S[i] + S[j]) % 256]
     ```
   * Encrypts/decrypts byte-by-byte via bitwise XOR:
     ```text
     Output = Input ^ K
     ```

---

## Project Structure

```text
.
├── encryptor.cpp   # Source code for file encryption
├── decryptor.cpp   # Source code for file decryption
├── file.txt        # Target file (must reside in same folder)
└── README.md       # Project documentation

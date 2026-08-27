#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// Performs standard RC4 encryption in-place on data
void rc4(vector<unsigned char> &data, const string &key)
{
    unsigned char S[256];
    int key_len = key.length();

    // KSA: Initialize state array
    for (int i = 0; i < 256; ++i)
    {
        S[i] = static_cast<unsigned char>(i);
    }

    // KSA: Scramble state array using key
    int j = 0;
    for (int i = 0; i < 256; ++i)
    {
        j = (j + S[i] + static_cast<unsigned char>(key[i % key_len])) % 256;
        swap(S[i], S[j]);
    }

    // PRGA: Generate keystream and XOR with data buffer
    int i = 0;
    j = 0;
    for (size_t n = 0; n < data.size(); ++n)
    {
        i = (i + 1) % 256;
        j = (j + S[i]) % 256;
        swap(S[i], S[j]);

        unsigned char K = S[(S[i] + S[j]) % 256];
        data[n] ^= K;
    }
}

int main()
{
    const string filename = "file.txt";
    const string key = "abc"; // Shared secret key

    // 1. Open and read file in binary mode
    ifstream inFile(filename, ios::binary);
    if (!inFile.is_open())
    {
        cerr << "Error: Unable to open " << filename << " for reading." << endl;
        return 1;
    }

    vector<unsigned char> buffer(
        (istreambuf_iterator<char>(inFile)),
        istreambuf_iterator<char>());
    inFile.close();

    // 2. Encrypt buffer
    rc4(buffer, key);

    // 3. Overwrite file with encrypted bytes
    ofstream outFile(filename, ios::binary | ios::trunc);
    if (!outFile.is_open())
    {
        cerr << "Error: Unable to open " << filename << " for writing." << endl;
        return 1;
    }

    outFile.write(reinterpret_cast<const char *>(buffer.data()), buffer.size());
    outFile.close();

    cout << "[+] Successfully encrypted " << filename << endl;
    return 0;
}

#include <iostream>
#include <deque>
#include <vector>
#include <iomanip>
#include "AES.h"  // 你自己的 AES 類別定義 header

int main() {
    AES aes;

    std::string plainText = "Hello AES CBC Mode!";
    std::deque<unsigned char> plain_(plainText.begin(), plainText.end());
    std::deque<unsigned char> key_ = {
        0x01, 0x02, 0x03, 0x04,
        0x05, 0x06, 0x07, 0x08,
        0x09, 0x0A, 0x0B, 0x0C,
        0x0D, 0x0E, 0x0F, 0x10
    };
    std::deque<unsigned char> iv_ = {
        0x10, 0x0F, 0x0E, 0x0D,
        0x0C, 0x0B, 0x0A, 0x09,
        0x08, 0x07, 0x06, 0x05,
        0x04, 0x03, 0x02, 0x01
    };

    std::deque<unsigned char> encrypted, decrypted;

    // Encrypt
    bool enc_ok = aes.EncryptCBC(plain_, key_, iv_, encrypted);
    if (!enc_ok) {
        std::cout << "Encrypt failed!" << std::endl;
        return 1;
    }

    std::cout << "Encrypted bytes (" << encrypted.size() << "):" << std::endl;
    for (auto b : encrypted)
        printf("%02X ", b);
    std::cout << "\n" << std::endl;

    // Decrypt
    bool dec_ok = aes.DecryptCBC(encrypted, key_, iv_, decrypted);
    if (!dec_ok) {
        std::cout << "Decrypt failed!" << std::endl;
        return 1;
    }

    std::cout << "Decrypted bytes (" << decrypted.size() << "):" << std::endl;
    for (auto b : decrypted)
        printf("%02X ", b);
    std::cout << "\n" << std::endl;

    std::string recovered(decrypted.begin(), decrypted.end());
    std::cout << "Recovered text: [" << recovered << "]" << std::endl;

    return 0;
}

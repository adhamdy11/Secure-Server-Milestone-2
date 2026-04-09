#include "security.h"
#include <openssl/evp.h>
#include <cstring>
#include <sstream>
#include <iomanip>
#include <vector>
#include <cstdlib>

static const unsigned char AES_KEY[] = "1234567890abcdef";
static const unsigned char AES_IV[]  = "abcdef1234567890";

std::string to_hex(const unsigned char* data, int len) {
    std::stringstream ss;
    for (int i = 0; i < len; i++) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)data[i];
    }
    return ss.str();
}

std::vector<unsigned char> from_hex(const std::string& hex) {
    std::vector<unsigned char> bytes;
    for (size_t i = 0; i < hex.length(); i += 2) {
        std::string byteString = hex.substr(i, 2);
        unsigned char byte = (unsigned char) strtol(byteString.c_str(), nullptr, 16);
        bytes.push_back(byte);
    }
    return bytes;
}

std::string aes_encrypt(const std::string& plaintext) {
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();

    unsigned char ciphertext[1024];
    int len = 0;
    int ciphertext_len = 0;

    EVP_EncryptInit_ex(ctx, EVP_aes_128_cbc(), nullptr, AES_KEY, AES_IV);
    EVP_EncryptUpdate(ctx, ciphertext, &len,
                      (unsigned char*)plaintext.c_str(),
                      plaintext.length());
    ciphertext_len = len;

    EVP_EncryptFinal_ex(ctx, ciphertext + len, &len);
    ciphertext_len += len;

    EVP_CIPHER_CTX_free(ctx);

    return to_hex(ciphertext, ciphertext_len);
}

std::string aes_decrypt(const std::string& ciphertext_hex) {
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();

    std::vector<unsigned char> ciphertext = from_hex(ciphertext_hex);

    unsigned char plaintext[1024];
    int len = 0;
    int plaintext_len = 0;

    EVP_DecryptInit_ex(ctx, EVP_aes_128_cbc(), nullptr, AES_KEY, AES_IV);
    EVP_DecryptUpdate(ctx, plaintext, &len, ciphertext.data(), ciphertext.size());
    plaintext_len = len;

    EVP_DecryptFinal_ex(ctx, plaintext + len, &len);
    plaintext_len += len;

    EVP_CIPHER_CTX_free(ctx);

    return std::string((char*)plaintext, plaintext_len);
}

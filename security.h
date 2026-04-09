#ifndef SECURITY_H
#define SECURITY_H

#include <string>

std::string aes_encrypt(const std::string& plaintext);
std::string aes_decrypt(const std::string& ciphertext_hex);

#endif

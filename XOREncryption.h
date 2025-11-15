#ifndef XOR_ENCRYPTION_H
#define XOR_ENCRYPTION_H

#include <Arduino.h>

class XOREncryption {
public:
    XOREncryption(const uint8_t *key, size_t keyLen);

    String encrypt(const String &hexData);
    String decrypt(const String &hexData);

private:
    const uint8_t *m_key;
    size_t m_keyLen;

    uint8_t hexCharToVal(char c);
    void xorCipher(uint8_t *data, size_t dataLen);
    uint8_t *hexToBytes(const String &hex, size_t &outLen);
    String bytesToHex(const uint8_t *bytes, size_t len);
};

#endif

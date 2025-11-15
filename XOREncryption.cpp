#include "XOREncryption.h"

XOREncryption::XOREncryption(const uint8_t *key, size_t keyLen) {
    m_key = key;
    m_keyLen = keyLen;
}

uint8_t XOREncryption::hexCharToVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
    return 0;
}

uint8_t *XOREncryption::hexToBytes(const String &hex, size_t &outLen) {
    if (hex.length() % 2 != 0) return nullptr;

    outLen = hex.length() / 2;
    uint8_t *buffer = (uint8_t *)malloc(outLen);
    if (!buffer) return nullptr;

    for (size_t i = 0; i < outLen; i++) {
        uint8_t hi = hexCharToVal(hex[2 * i]);
        uint8_t lo = hexCharToVal(hex[2 * i + 1]);
        buffer[i] = (hi << 4) | lo;
    }
    return buffer;
}

String XOREncryption::bytesToHex(const uint8_t *bytes, size_t len) {
    const char *hexChars = "0123456789ABCDEF";
    String hexString = "";
    for (size_t i = 0; i < len; i++) {
        hexString += hexChars[(bytes[i] >> 4) & 0x0F];
        hexString += hexChars[bytes[i] & 0x0F];
    }
    return hexString;
}

void XOREncryption::xorCipher(uint8_t *data, size_t dataLen) {
    if (m_keyLen == 0) return;
    for (size_t i = 0; i < dataLen; i++) {
        data[i] ^= m_key[i % m_keyLen];
    }
}

String XOREncryption::encrypt(const String &hexData) {
    size_t len = 0;
    uint8_t *data = hexToBytes(hexData, len);
    if (!data) return "";

    xorCipher(data, len);
    String result = bytesToHex(data, len);

    free(data);
    return result;
}

String XOREncryption::decrypt(const String &hexData) {
    // XOR decrypt = XOR encrypt
    return encrypt(hexData);
}

#include <Arduino.h>
#include "XOREncryption.h"

uint8_t key[] = { 0x1A, 0x2B, 0x3C, 0x4D };
XOREncryption xorEnc(key, sizeof(key));

void setup() {
  Serial.begin(115200);
  delay(1000);

  String plainHex = "AC74EE124B000111000001012081";
  Serial.println("Plain HEX: " + plainHex);

  String encrypted = xorEnc.encrypt(plainHex);
  Serial.println("Encrypted HEX: " + encrypted);

  String decrypted = xorEnc.decrypt(encrypted);
  Serial.println("Decrypted HEX: " + decrypted);

  if (decrypted == plainHex)
    Serial.println("Success: Decrypted matches original!");
  else
    Serial.println("Failure: Mismatch!");
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();  // remove \r or spaces
    Serial.println("Full Input: " + input);

    String encrypted = xorEnc.encrypt(input);
    Serial.println("Encrypted HEX: " + encrypted);
  
    String decrypted = xorEnc.decrypt(encrypted);
    Serial.println("Decrypted HEX: " + decrypted);
  
    if (decrypted == input)
      Serial.println("Success: Decrypted matches original!");
    else
      Serial.println("Failure: Mismatch!");

    
  }
}

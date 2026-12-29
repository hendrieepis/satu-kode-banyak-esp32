#include "papan.h"

void setup() {
  Serial.begin(115200);
  pinMode(RELAY, OUTPUT);
  digitalWrite(RELAY, MATI);
}

void loop() {
  Serial.printf("pin %d: mati\n", RELAY);
  digitalWrite(RELAY, MATI);
  delay(5000);

  Serial.printf("pin %d: nyala\n", RELAY);
  digitalWrite(RELAY, NYALA);
  delay(1000);
}

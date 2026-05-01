#include <Arduino.h>

const int relay1 = 26;
const int relay2 = 25;
const int button1 = 27;
const int button2 = 14;

int lastState1 = HIGH;
int currentState1;

int lastState2 = HIGH;
int currentState2;

bool relay1State = LOW;
bool relay2State = LOW;

void setup() {
  Serial.begin(115200);

  pinMode(relay1, OUTPUT);
  pinMode(relay2, OUTPUT);
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);

  digitalWrite(relay1, relay1State);
  digitalWrite(relay2, relay2State);
}

void loop() {
  currentState1 = digitalRead(button1);
  currentState2 = digitalRead(button2);

  // --- BUTTON INPUT TEST (added) ---
  Serial.print("B1=");
  Serial.print(currentState1);
  Serial.print("   B2=");
  Serial.println(currentState2);
  // ----------------------------------

  // Button 1 toggle on release
  if (lastState1 == LOW && currentState1 == HIGH) {
    relay1State = !relay1State;
    digitalWrite(relay1, relay1State);
    Serial.println("Button 1 pressed");
  }

  // Button 2 toggle on release
  if (lastState2 == LOW && currentState2 == HIGH) {
    relay2State = !relay2State;
    digitalWrite(relay2, relay2State);
    Serial.println("Button 2 pressed");
  }

  lastState1 = currentState1;
  lastState2 = currentState2;

  delay(1000); // keeps serial readable
}
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define PIR_PIN    14
#define LED_PIN    27
#define BUZZER_PIN 26

LiquidCrystal_I2C LCD(0x27, 16, 2);

bool previousMotion = false;

void alertBuzzer() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(100);
    digitalWrite(BUZZER_PIN, LOW);
    delay(100);
  }
}

void updateLCD(bool motion) {
  LCD.clear();
  LCD.setCursor(0, 0);
  if (motion) {
    LCD.print(">> ASTRONAUT <<");
    LCD.setCursor(0, 1);
    LCD.print("   DETECTED!   ");
  } else {
    LCD.print("MODULE EMPTY");
    LCD.setCursor(0, 1);
    LCD.print("NO ACTIVITY");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  LCD.init();
  LCD.backlight();

  LCD.setCursor(0, 0);
  LCD.print("MARS HABITAT");
  LCD.setCursor(0, 1);
  LCD.print("SYSTEM READY");
  delay(2000);

  updateLCD(false);
}

void loop() {
  bool motion = digitalRead(PIR_PIN);

  // Only act when state changes
  if (motion != previousMotion) {
    digitalWrite(LED_PIN, motion ? HIGH : LOW);
    updateLCD(motion);

    if (motion) {
      Serial.println("ALERT: Astronaut detected!");
      alertBuzzer();
    } else {
      Serial.println("Module clear.");
    }

    previousMotion = motion;
  }

  delay(100); // Shorter delay, more responsive
}
#include <Arduino.h>
#include "ui.h"
#include "config.h"
#include "globals.h"
#include "obstacle.h"   // isAvoiding()

// =====================================================
// 8. ĐỌC NÚT NHẤN
// =====================================================
bool buttonPressed(int pin) {
  if (digitalRead(pin) == LOW) {
    delay(25);
    if (digitalRead(pin) == LOW) {
      waitButtonRelease(pin);
      return true;
    }
  }
  return false;
}

void waitButtonRelease(int pin) {
  while (digitalRead(pin) == LOW) delay(1);
  delay(25);
}


// =====================================================
// 10. RGB & TRẠNG THÁI LED
// =====================================================
void RGB(int color) {
  switch (color) {
    case 0: digitalWrite(RED, LOW); digitalWrite(GREEN, HIGH); digitalWrite(BLUE, HIGH); break;
    case 1: digitalWrite(RED, HIGH); digitalWrite(GREEN, LOW); digitalWrite(BLUE, HIGH); break;
    case 2: digitalWrite(RED, HIGH); digitalWrite(GREEN, HIGH); digitalWrite(BLUE, LOW); break;
    case 3: digitalWrite(RED, LOW); digitalWrite(GREEN, LOW); digitalWrite(BLUE, HIGH); break;
    case 4: digitalWrite(RED, HIGH); digitalWrite(GREEN, LOW); digitalWrite(BLUE, LOW); break;
    case 5: digitalWrite(RED, LOW); digitalWrite(GREEN, HIGH); digitalWrite(BLUE, LOW); break;
    case 6: digitalWrite(RED, LOW); digitalWrite(GREEN, LOW); digitalWrite(BLUE, LOW); break;
    default: digitalWrite(RED, HIGH); digitalWrite(GREEN, HIGH); digitalWrite(BLUE, HIGH); break;
  }
}

void updateStatusLED() {
  unsigned long now = millis();
  if (isAvoiding()) {
    if (now - lastLedTick >= 100) {
      lastLedTick = now;
      ledBlinkState = !ledBlinkState;
      RGB(ledBlinkState ? 6 : 7);
    }
    return;
  }
  if (isCalib == 1) {
    if (now - lastLedTick >= 180) {
      lastLedTick = now;
      ledBlinkState = !ledBlinkState;
      RGB(ledBlinkState ? 3 : 7);
    }
    return;
  }
  if (trangThai == 9) {
    if (now - lastLedTick >= 500) {
      lastLedTick = now;
      ledBlinkState = !ledBlinkState;
      RGB(ledBlinkState ? 2 : 7);
    }
    return;
  }
  if (trangThai == 100 || (trangThai == 11 && sensor == 0)) {
    if (now - lastLedTick >= 120) {
      lastLedTick = now;
      ledBlinkState = !ledBlinkState;
      RGB(ledBlinkState ? 0 : 7);
    }
    return;
  }
  if (trangThai == 11) {
    if (speed_run_forward == nut3) RGB(5);
    else RGB(1);
  }
}


// =====================================================
// BUZZER
// =====================================================
void beep(int timer) {
  digitalWrite(BUZZER, HIGH);
  delay(timer);
  digitalWrite(BUZZER, LOW);
}

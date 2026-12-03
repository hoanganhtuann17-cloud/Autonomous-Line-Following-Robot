#include <Arduino.h>
#include "motor.h"
#include "config.h"

// =====================================================
// 12. ĐIỀU KHIỂN MOTOR
// =====================================================
void speed_run(int speedDC_left, int speedDC_right) {
  speedDC_left = constrain(speedDC_left, -4095, 4095);
  speedDC_right = constrain(speedDC_right, -4095, 4095);

  if (speedDC_left < 0) {
    ledcWrite(LPWM, 4095 + speedDC_left);
    digitalWrite(LDIR, HIGH);
  } else {
    ledcWrite(LPWM, speedDC_left);
    digitalWrite(LDIR, LOW);
  }

  if (speedDC_right < 0) {
    ledcWrite(RPWM, 4095 + speedDC_right);
    digitalWrite(RDIR, HIGH);
  } else {
    ledcWrite(RPWM, speedDC_right);
    digitalWrite(RDIR, LOW);
  }
}

void handleAndSpeed(int angle, int speed1) {
  int speedLeft = speed1 + angle;
  int speedRight = speed1 - angle;

  speedLeft = constrain(speedLeft, -4095, 4095);
  speedRight = constrain(speedRight, -4095, 4095);

  speed_run(speedLeft, speedRight);
}

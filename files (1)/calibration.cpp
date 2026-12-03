#include <Arduino.h>
#include <EEPROM.h>
#include "calibration.h"
#include "config.h"
#include "globals.h"
#include "motor.h"
#include "ui.h"

// =====================================================
// 9. HIỆU CHUẨN CẢM BIẾN
// =====================================================
void startCalibration() {
  speed_run(0, 0);
  for (int i = 0; i < 8; i++) {
    black_value[i] = 5000;
    white_value[i] = 0;
    compare_value[i] = 2500;
  }
  isCalib = 1; calibrationValid = false; start = 0; cnt = 0; cnt1 = 0;
  Serial.println("\n========== BAT DAU HIEU CHUAN ==========");
  beep(100);
}

void updateLine() {
  for (int i = 0; i < 8; i++) {
    if (black_value[i] == 5000) black_value[i] = 4095;
    if (sensorValue[i] < black_value[i]) black_value[i] = sensorValue[i];
    if (sensorValue[i] > white_value[i]) white_value[i] = sensorValue[i];
    compare_value[i] = (black_value[i] + white_value[i]) / 2;
  }
}

void showCalibrationResult() {
  Serial.println("\n========== KET QUA HIEU CHUAN ==========");
  for (int i = 0; i < 8; i++) {
    int diff = (int)white_value[i] - (int)black_value[i];
    Serial.printf("S%d | Trang: %u | Den: %u | Chenh lech: %d\n", i + 1, black_value[i], white_value[i], diff);
  }
}

void finishCalibration() {
  speed_run(0, 0);
  showCalibrationResult();
  bool valid = true;
  for (int i = 0; i < 8; i++) {
    if (white_value[i] <= black_value[i] + 250) valid = false;
  }

  if (!valid) {
    Serial.println("HIEU CHUAN THAT BAI!");
    isCalib = 0; calibrationValid = false;
    RGB(0); beep(700); RGB(7);
    return;
  }

  for (int i = 0; i < 8; i++) {
    EEPROM.write(2 * i, black_value[i] / 16);
    EEPROM.write((2 * i) + 1, black_value[i] % 16);
    EEPROM.write(16 + (2 * i), white_value[i] / 16);
    EEPROM.write(17 + (2 * i), white_value[i] % 16);
  }
  EEPROM.commit();

  isCalib = 0; calibrationValid = true; start = 1;
  speed_run_forward = 0; trangThai = 9; pattern = 11;
  lastPos = 0; servoPwm = 0;

  Serial.println("HIEU CHUAN THANH CONG! Nhan SW2 de chay.");
  RGB(1); beep(100); delay(80); beep(100); delay(80); beep(300);
}

void readEeprom() {
  for (int i = 0; i < 8; i++) {
    black_value[i] = EEPROM.read(i * 2) * 16 + EEPROM.read((i * 2) + 1);
    white_value[i] = EEPROM.read(16 + (2 * i)) * 16 + EEPROM.read(17 + (2 * i));
    compare_value[i] = (black_value[i] + white_value[i]) / 2;
  }
}

void validateCalibration() {
  calibrationValid = true;
  for (int i = 0; i < 8; i++) {
    if (white_value[i] <= black_value[i] + 250 || white_value[i] > 4095 || black_value[i] > 4095) {
      calibrationValid = false;
      break;
    }
  }
}


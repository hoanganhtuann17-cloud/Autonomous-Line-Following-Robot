#include <EEPROM.h>
#include <Arduino.h>

// ==============================================================================
// XE ĐUA DÒ LINE PID ESP32 - BẢN THI ĐẤU CHÍNH THỨC (FPTU F-MAZESOLVING)
// ------------------------------------------------------------------------------
// ĐÃ CHỨNG MINH THỰC TẾ: THUẬT TOÁN ĐÃ QUA HOÀN HẢO!
// Cập nhật khắc phục hiện tượng sụt pin:
// 1. Tăng nhẹ AV_SIDE_MS lên 190ms (né rộng thêm 3cm, chống quẹt sườn hộp).
// 2. Tăng AV_PASS_MS lên 280ms (đuôi xe vượt hẳn qua hộp rồi mới bẻ lái vào line).
// 3. Tăng PWM né lên 1500 (giữ lực kéo ổn định kể cả khi pin tụt áp).
// ==============================================================================

#include "config.h"
#include "globals.h"
#include "timer.h"
#include "sensors.h"
#include "pid_control.h"
#include "calibration.h"
#include "motor.h"
#include "ui.h"
#include "obstacle.h"
#include "line_follow.h"

// =====================================================
// 4. SETUP
// =====================================================
void setup() {
  Serial.begin(115200);
  delay(300);

  pinMode(LDIR, OUTPUT);
  pinMode(RDIR, OUTPUT);
  pinMode(BUTTON1, INPUT_PULLUP);
  pinMode(BUTTON2, INPUT_PULLUP);
  pinMode(BUTTON3, INPUT_PULLUP);

  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RDIR, LOW);
  digitalWrite(LDIR, LOW);

  ledcAttach(LPWM, 2000, 12);
  ledcAttach(RPWM, 2000, 12);

  RGB(7);
  digitalWrite(BUZZER, LOW);
  speed_run(0, 0);

  trangThai = 9;
  pattern = 11;
  start = 0;

  EEPROM.begin(EEPROM_SIZE);
  readEeprom();
  validateCalibration();

  RGB(2);
  beep(60); delay(60); beep(60); delay(100);
  RGB(7);

  Serial.println();
  Serial.println("==================================================");
  Serial.println(" XE DO LINE ESP32 - BẢN THI ĐẤU CHÍNH THỨC");
  Serial.println("==================================================");

  if (calibrationValid) {
    Serial.printf("Da co du lieu calib. SW2 = %d (An toan) | SW3 = %d (Nhanh)\n", nut2, nut3);
  } else {
    Serial.println("Chua hieu chuan! Nhan SW1 de hieu chuan.");
  }

  lastCounterTick = millis();
  lastLoopUs = micros();
}


// =====================================================
// 14. KHỞI ĐỘNG & VÒNG LẶP CHÍNH (CHUẨN 500Hz)
// =====================================================
void startRaceRun(int targetSpeed, const char* label) {
  beep(100);
  start = 1;
  trangThai = 10;
  pattern = 11;
  cnt = 0;
  cnt1 = 0;
  lastPos = 0;
  posPID = 0;
  servoPwm = 0;
  RememberLine = 0;
  lastTurnBias = -1;
  obstacleSeenSince = 0;
  lastAvoidFinished = 0;
  lostLineSince = 0;
  straightSince = 0;
  avoidCount = 0;
  lastLoopUs = micros();
  speed_run_forward = targetSpeed;
  Serial.printf("%s: BAT DAU CHAY TOC DO %d.\n", label, targetSpeed);
}

void loop() {
  // Điều nhịp chu kỳ điều khiển chuẩn xác 2ms (500Hz) không rung giật
  unsigned long nowUs = micros();
  if (nowUs - lastLoopUs < LOOP_DT_US) {
    return;
  }
  lastLoopUs = nowUs;

  updateCounters();
  read_sensor();

  if (start == 0) {
    speed_run(0, 0);
    if (isCalib == 0) {
      updateStatusLED();
      if (buttonPressed(BUTTON1)) startCalibration();
      else if (buttonPressed(BUTTON2)) {
        if (calibrationValid) {
          startRaceRun(nut2, "SW2 (AN TOAN)");
        } else {
          Serial.println("CHUA HIEU CHUAN!"); RGB(0); beep(500);
        }
      }
      else if (buttonPressed(BUTTON3)) {
        if (calibrationValid) {
          startRaceRun(nut3, "SW3 (NHANH)");
        } else {
          Serial.println("CHUA HIEU CHUAN!"); RGB(0); beep(500);
        }
      }
    } else {
      updateLine();
      updateStatusLED();
      if (buttonPressed(BUTTON1)) finishCalibration();
    }
    if (start == 0) return;
  }

  PID();
  handleObstacle();

  switch (trangThai) {
    case 9:
      speed_run(0, 0);
      if (buttonPressed(BUTTON2)) {
        startRaceRun(nut2, "SW2 (AN TOAN)");
      }
      else if (buttonPressed(BUTTON3)) {
        startRaceRun(nut3, "SW3 (NHANH)");
      }
      break;
    case 91: handleAndSpeed(servoPwm, 0); break;
    case 10: trangThai = 11; break;
    case 11: runforwardline(speed_run_forward); break;
    case 100: speed_run(0, 0); break;
    default: trangThai = 11; break;
  }

  updateStatusLED();
}

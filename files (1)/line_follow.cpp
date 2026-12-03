#include <Arduino.h>
#include "line_follow.h"
#include "config.h"
#include "globals.h"
#include "motor.h"
#include "ui.h"
#include "sensors.h"
#include "pid_control.h"
#include "obstacle.h"

// =====================================================
// 13. CHẠY BÁM LINE THÔNG MINH (Ô VUÔNG, GIAO LỘ, CUA GẮT)
// =====================================================
void runforwardline(int tocdo) {
  PID();
  int effectiveSpeed = computeAdaptiveSpeed(tocdo);

  switch (pattern) {
    case 10:
      pattern = 11;
      break;

    case 11:
      // Cập nhật hướng rẽ khi line lệch về phía rìa
      if ((sensor & 0x03) != 0 && (sensor & 0xE0) == 0) {
        RememberLine = 1;
        lastTurnBias = 1;
        cnt = 0;
      } else if ((sensor & 0xC0) != 0 && (sensor & 0x07) == 0) {
        RememberLine = -1;
        lastTurnBias = -1;
        cnt = 0;
      } else if (sensor != 0) {
        if (posPID > 1500) lastTurnBias = 1;
        else if (posPID < -1500) lastTurnBias = -1;
      }

      // Giữ trí nhớ cua gấp đủ lâu (180ms) để không bị xóa hụt khi xe lao nhanh
      if (cnt > 180) RememberLine = 0;

      if (sensor == 0b00000000) {
        if (cnt1 > 3000) {
          trangThai = 100; pattern = 100;
          speed_run(0, 0);
          if (!lostLineBeeped) { beep(150); lostLineBeeped = true; }
        }
        else if (RememberLine != 0) {
          lostLineSince = 0;
          turnTick = millis();
          if (RememberLine == 1) { speed_run(1150, -1450); pattern = 21; }
          else { speed_run(-1450, 1150); pattern = 31; }
        } else {
          // Chạy thẳng tối thiểu 12ms rồi lập tức xoay thu đầu lùi nhẹ (-1450, +1150) tại chỗ:
          // tuyệt đối không lao đầu tới trước vượt khoảng trắng sang vạch làn bên cạnh!
          if (lostLineSince == 0) lostLineSince = millis();
          unsigned long lostMs = millis() - lostLineSince;

          if (lostMs < 12) {
            handleAndSpeed(0, (tocdo * 60) / 100);
          } else if (lostMs < 550) {
            if (lastTurnBias == 1) speed_run(1150, -1450);
            else speed_run(-1450, 1150);
          } else {
            speed_run(0, 0);
            if (!lostLineBeeped) { beep(50); lostLineBeeped = true; }
          }
        }
        break;
      } else {
        cnt1 = 0;
        lostLineSince = 0;
        lostLineBeeped = false;

        // Chỉ coi là giao lộ đối xứng khi CHẠM ĐỒNG THỜI CẢ HAI BÊN (0xC0 & 0x03) với >= 5 mắt đen,
        // tránh kích nhầm ở góc vuông 90 độ bị lệch 1 bên (như 0b00111111 hay 0b11111100)
        bool wideSymmetricCross = (((sensor & 0xC0) != 0) && ((sensor & 0x03) != 0) && (countSensorBits() >= 5));
        if (wideSymmetricCross) {
          lastTurnBias = -1; // Đồng bộ bám thành trái nếu sau vạch chữ T là khoảng trắng
          int crossSpeed = (effectiveSpeed > 1550) ? 1550 : effectiveSpeed;
          handleAndSpeed(servoPwm / 4, crossSpeed);
          break;
        }

        // Các góc cua 90 độ / cua chữ S / cạnh ô vuông: chạy PID toàn phần + tự hãm tốc vào cua!
        handleAndSpeed(servoPwm, effectiveSpeed);
      }
      break;

    case 12:
      turnTick = millis();
      if (RememberLine == 1) { speed_run(1150, -1450); pattern = 21; }
      else if (RememberLine == -1) { speed_run(-1450, 1150); pattern = 31; }
      else { pattern = 11; }
      break;

    case 21: // Xoay thu đầu sang PHẢI tại chỗ cho tới khi bắt lại line vào vùng trung tâm
      speed_run(1150, -1450);
      if ((sensor & 0x3C) != 0 || ((millis() - turnTick > 140) && (sensor & 0x7E) != 0) || (millis() - turnTick > 550)) {
        pattern = 11;
        RememberLine = 0;
        cnt = 0;
        lostLineSince = 0;
        lastPos = (sensor != 0) ? posPID : 2000;
      }
      break;

    case 31: // Xoay thu đầu sang TRÁI tại chỗ cho tới khi bắt lại line vào vùng trung tâm
      speed_run(-1450, 1150);
      if ((sensor & 0x3C) != 0 || ((millis() - turnTick > 140) && (sensor & 0x7E) != 0) || (millis() - turnTick > 550)) {
        pattern = 11;
        RememberLine = 0;
        cnt = 0;
        lostLineSince = 0;
        lastPos = (sensor != 0) ? posPID : -2000;
      }
      break;

    case 41: case 42: case 43: case 44: case 45: case 46: case 47:
      runAvoidance();
      break;

    case 100:
      speed_run(0, 0);
      break;

    default:
      pattern = 11;
      break;
  }
}


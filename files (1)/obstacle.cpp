#include <Arduino.h>
#include "obstacle.h"
#include "config.h"
#include "globals.h"
#include "motor.h"
#include "ui.h"

// =====================================================
// 11. THUẬT TOÁN NÉ VẬT CẢN LIÊN TỤC (TỰ ĐỘNG & AN TOÀN)
// =====================================================
bool isAvoiding() {
  return (pattern >= 41 && pattern <= 47);
}

void avoidNext(unsigned char nextPattern) {
  pattern = nextPattern;
  avoidTick = millis();
  Serial.print("NE VAT CAN -> BUOC: ");
  Serial.println(pattern);
}

bool avoidElapsed(unsigned long ms) {
  return (millis() - avoidTick >= ms);
}

// Quét vật cản & kích hoạt chu trình né liên tục (bảo vệ cả lúc bám line lẫn lúc vừa ôm cua)
void handleObstacle() {
  if (!(trangThai == 11 && (pattern == 11 || pattern == 21 || pattern == 31))) {
    obstacleSeenSince = 0;
    return;
  }

  // Khóa ngắn AV_LOCKOUT_MS (750ms) để né xong vật 1 là sẵn sàng né ngay vật 2!
  if (lastAvoidFinished != 0 && (millis() - lastAvoidFinished < AV_LOCKOUT_MS)) {
    obstacleSeenSince = 0;
    return;
  }

  // Đọc cảm biến E18 (LOW = có vật cản)
  if (digitalRead(BUTTON1) == LOW) {
    if (obstacleSeenSince == 0) obstacleSeenSince = millis();

    // Giữ liên tục >= AV_DETECT_MS là kích hoạt phanh ngay
    if (millis() - obstacleSeenSince >= AV_DETECT_MS) {
      obstacleSeenSince = 0;

      // 1. PHANH HÃM ĐÀ ÊM ÁI (không bật ngược đầu xe trên mặt bạt bám)
      if (speed_run_forward >= 1900) {
        speed_run(AV_BRAKE_PWM_HIGH, AV_BRAKE_PWM_HIGH);
        delay(AV_BRAKE_MS_HIGH);
      } else {
        speed_run(AV_BRAKE_PWM_LOW, AV_BRAKE_PWM_LOW);
        delay(AV_BRAKE_MS_LOW);
      }
      speed_run(0, 0);
      delay(40); // Nhả lực 40ms cho đầu xe hạ sát mặt bạt trước khi lùi

      // 2. LÙI ÊM TẠO KHOẢNG TRỐNG: không giật bốc đầu
      speed_run(AV_BACK_PWM, AV_BACK_PWM);
      delay(AV_BACK_MS);
      speed_run(0, 0);
      delay(50);

      #if MODE_JUST_STOP == 1
        trangThai = 100;
        pattern = 100;
        RGB(0);
        digitalWrite(BUZZER, HIGH);
        delay(200);
        digitalWrite(BUZZER, LOW);
        Serial.println("\n[ALERT] PHANH DUNG HOAN HAO TRUOC VAT CAN!");
      #else
        avoidCount++;
        Serial.printf("\n[ALERT] PHAT HIEN VAT CAN #%d -> KICH HOAT NE!\n", avoidCount);
        beep(70);
        avoidNext(41); // Bắt đầu Bước 41
      #endif
    }
  } else {
    obstacleSeenSince = 0;
  }
}

void runAvoidance() {
  const int D = AVOID_DIR;   // D = -1 (NÉ SANG TRÁI), D = +1 (NÉ SANG PHẢI)

  switch (pattern) {
    case 41: // Bước 1: Xoay nhẹ hướng né
      speed_run(D * AV_TURN_PWM, -D * AV_TURN_PWM);
      if (avoidElapsed(AV_TURN_OUT_MS)) avoidNext(42);
      break;

    case 42: // Bước 2: Nhích chéo thoát hông vật cản
      speed_run(AV_FWD_PWM, AV_FWD_PWM);
      if (avoidElapsed(AV_SIDE_MS)) avoidNext(43);
      break;

    case 43: // Bước 3: Xoay ngược lại nắn xe song song với line
      speed_run(-D * AV_TURN_PWM, D * AV_TURN_PWM);
      if (avoidElapsed(AV_TURN_BACK_MS)) avoidNext(44);
      break;

    case 44: // Bước 4: Đi thẳng vượt hẳn qua chiều dài vật cản
      speed_run(AV_FWD_PWM, AV_FWD_PWM);
      if (avoidElapsed(AV_PASS_MS)) avoidNext(45);
      break;

    case 45: // Bước 5: Xoay đầu chéo hướng về đường line gốc
      speed_run(-D * AV_TURN_PWM, D * AV_TURN_PWM);
      if (avoidElapsed(AV_TURN_LINE_MS)) {
        // Định hướng bộ lọc cô lập về phía line gốc (tránh bắt nhầm vạch biên ngoài cùng)
        lastPos = (D == -1) ? 7500 : -7500;
        avoidNext(46);
      }
      break;

    case 46: // Bước 6: Tiến êm ái tìm lại đúng đường line gốc
      speed_run(1350, 1350);

      // Bỏ qua mắt biên ngoài cùng phía đối diện (tránh vạch giới hạn sân nếu có)
      if (avoidElapsed(35) && ((D == -1) ? ((sensor & 0x7F) != 0) : ((sensor & 0xFE) != 0))) {
        avoidNext(47); // Chuyển sang Bước 47: Bẻ lái ngậm line trung tâm!
      }
      else if (avoidElapsed(AV_FIND_TIMEOUT)) {
        speed_run(0, 0);
        Serial.println("[RADAR] TIM LINE TIMEOUT.");
        trangThai = 100;
        pattern = 100;
        beep(400);
      }
      break;

    case 47: // Bước 7: ÉP LÁI "NGẬM LINE" - Nắn xe thẳng hàng với đường line
      speed_run(D * AV_ALIGN_OUT_PWM, -D * AV_ALIGN_IN_PWM);

      if ((sensor & 0x3C) != 0 || avoidElapsed(AV_ALIGN_MAX_MS)) {
        beep(50);

        pattern = 11;
        RememberLine = 0;
        lastTurnBias = D;
        lostLineBeeped = false;
        lostLineSince = 0;
        obstacleSeenSince = 0;
        lastAvoidFinished = millis(); // Chỉ khóa ngắn 750ms để sẵn sàng né vật tiếp theo!
        straightSince = 0;
        cnt = 0;
        cnt1 = 0;
        lastPos = 0;
        posPID = 0;
        servoPwm = 0;
        calPID = 1;
        handleAndSpeed(0, speed_run_forward);

        Serial.println("[RADAR] DA KHOA LINE TRUNG TAM -> TIEP TUC CHAY & SAN SANG NE VAT TIEP!");
      }
      break;
  }
}


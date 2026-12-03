#include <Arduino.h>
#include "pid_control.h"
#include "config.h"
#include "globals.h"

// =====================================================
// 7. THUẬT TOÁN PID NÂNG CAO (500Hz + CHỐNG QUÁ LỐ)
// =====================================================
void PID() {
  if (calPID == 1) {
    long sum = 0, avg = 0;
    long i, iP, iD, iRet;

    for (int j = 0; j < 8; j++) {
      avg += (long)sensorPID[j] * (j * 3000);
      sum += sensorPID[j];
    }

    if (sum <= 0) {
      calPID = 0;
      return;
    }

    i = (avg / sum) - 10500;
    posPID = i;

    // Khuếch đại lực bám tâm khi chạy nhanh & dập dao động bằng D
    kp = 1.35f;
    kd = 26;

    iP = (long)(kp * i);
    iD = (long)kd * (i - lastPos);
    iRet = iP + iD;

    // Cho phép biên độ đánh lái tới ±2400 để bánh trong biết ghì/đảo chiều khi cua gắt!
    servoPwm = constrain((int)(iRet / 4), -2400, 2400);

    lastPos = i;
    calPID = 0;
  }
}

int computeAdaptiveSpeed(int baseSpeed) {
  long err = labs(posPID);

  // Theo dõi chạy thẳng ổn định để bứt tốc ở chế độ SW3
  if (err < 1200 && sensor != 0) {
    if (straightSince == 0) straightSince = millis();
  } else {
    straightSince = 0;
  }

  // Giảm tốc chủ động cực sâu khi vào cua gắt / góc vuông để đầu xe xoay tại chỗ không văng ra vạch ngoài
  if (err > 2000) {
    int minCurveSpeed = (baseSpeed >= 1900) ? 650 : 450;
    long drop = ((err - 2000) * (baseSpeed - minCurveSpeed)) / 8500;
    return constrain(baseSpeed - (int)drop, minCurveSpeed, baseSpeed);
  }

  // Bứt tốc đường thẳng khi chạy chế độ SW3 (nut3 >= 2000)
  if (baseSpeed >= 1900 && straightSince != 0 && (millis() - straightSince >= TURBO_STRAIGHT_MS)) {
    return TURBO_MAX_PWM;
  }

  return baseSpeed;
}


#include <Arduino.h>
#include "sensors.h"
#include "config.h"
#include "globals.h"
#include "obstacle.h"   // isAvoiding()

// =====================================================
// 6. ĐỌC CẢM BIẾN LINE (8 MẮT)
// =====================================================
void read_sensor() {
  unsigned char temp = 0;

  sensorValue[0] = 4095 - analogRead(36);
  sensorValue[1] = 4095 - analogRead(39);
  sensorValue[2] = 4095 - analogRead(34);
  sensorValue[3] = 4095 - analogRead(35);
  sensorValue[4] = 4095 - analogRead(32);
  sensorValue[5] = 4095 - analogRead(33);
  sensorValue[6] = 4095 - analogRead(25);
  sensorValue[7] = 4095 - analogRead(26);

  for (int j = 0; j < 8; j++) {
    if (isCalib == 0 && calibrationValid) {
      if (sensorValue[j] < black_value[j]) sensorValue[j] = black_value[j];
      if (sensorValue[j] > white_value[j]) sensorValue[j] = white_value[j];

      // Cắt nhiễu nền gạch/vân đá (~18% ngưỡng nền trắng) để PID bám line sạch tuyệt đối
      unsigned int noiseFloor = black_value[j] + (white_value[j] - black_value[j]) / 6;
      if (sensorValue[j] <= noiseFloor) {
        sensorPID[j] = 0;
      } else {
        sensorPID[j] = map(sensorValue[j], noiseFloor, white_value[j], 0, 3000);
      }
    }

    temp = temp << 1;
    if (sensorValue[j] > compare_value[j]) temp |= 0x01;
    else temp &= 0xFE;
  }
  sensor = temp;

  // BỘ LỌC CÔ LẬP CỤM VẠCH DUY NHẤT:
  // Khi xuất hiện nhiều vạch đen gần nhau (Hình 1 & Hình 2), chỉ giữ lại cụm vạch liên tục
  // bám gần nhất với quỹ đạo hiện tại; mọi vạch lân cận/biên đều bị triệt tiêu hoàn toàn!
  if (isCalib == 0 && calibrationValid) {
    isolateCurrentLine();
  }

  calPID = 1; // Tính PID mỗi chu kỳ 500Hz, không bỏ nhịp!
}

// =====================================================
// 6B. THUẬT TOÁN CÔ LẬP VẠCH LINE DUY NHẤT (THEO CỤM)
// =====================================================
void isolateCurrentLine() {
  if (sensor == 0) return;

  // Vị trí thực tế dạng số thực của line ở khung trước (0.0 -> 7.0)
  float lastIdx = constrain((lastPos + 10500.0f) / 3000.0f, 0.0f, 7.0f);

  // Gom tất cả các cụm vạch liên tục [cStart .. cEnd] đang thấy
  int cStarts[4];
  int cEnds[4];
  int nClusters = 0;

  int j = 0;
  while (j < 8 && nClusters < 4) {
    if (sensorValue[j] > compare_value[j]) {
      int cStart = j;
      while (j < 8 && sensorValue[j] > compare_value[j]) j++;
      cStarts[nClusters] = cStart;
      cEnds[nClusters] = j - 1;
      nClusters++;
    } else {
      j++;
    }
  }

  if (nClusters == 0) return;

  int chosen = 0;
  if (!isAvoiding() && nClusters >= 2) {
    // QUY TẮC BÁM THÀNH TRÁI PHÁ VÒNG LẶP (LEFT-HAND WALL RULE):
    // Với tổ ong lục giác, 4 hình chữ nhật rỗng, 4 hình thoi và 5 vòng Olympic:
    // Lối vào và lối ra đều nối với biên ngoài; luôn bám cụm ngoài cùng bên TRÁI (index 0, j=0)
    // đảm bảo 100% đi dọc biên ngoài thoát thẳng ra ngoài mà KHÔNG BAO GIỜ kẹt vòng lặp bên trong!
    chosen = 0;
  } else {
    float bestScore = 999.0f;
    for (int idx = 0; idx < nClusters; idx++) {
      float center = (cStarts[idx] + cEnds[idx]) * 0.5f;
      float intervalDist = 0.0f;
      if (lastIdx < cStarts[idx]) intervalDist = cStarts[idx] - lastIdx;
      else if (lastIdx > cEnds[idx]) intervalDist = lastIdx - cEnds[idx];

      float score = intervalDist + 0.15f * fabs(center - lastIdx);
      if (score < bestScore) {
        bestScore = score;
        chosen = idx;
      }
    }
  }

  int bestStart = cStarts[chosen];
  int bestEnd = cEnds[chosen];

  // Chỉ giữ lại duy nhất cụm [bestStart..bestEnd], xóa sạch các vạch lân cận khác
  unsigned char cleanSensor = 0;
  for (int k = 0; k < 8; k++) {
    bool inCluster = (k >= bestStart && k <= bestEnd);
    if (!inCluster) {
      sensorPID[k] = 0;
    }
    cleanSensor = cleanSensor << 1;
    if (inCluster) cleanSensor |= 0x01;
  }
  sensor = cleanSensor;
}


int countSensorBits() {
  int n = 0;
  for (int i = 0; i < 8; i++) {
    if (sensor & (1 << i)) n++;
  }
  return n;
}

unsigned char sensorMask(unsigned char mask) {
  return (sensor & mask);
}

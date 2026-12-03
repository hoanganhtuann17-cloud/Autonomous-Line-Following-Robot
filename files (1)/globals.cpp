#include "globals.h"

int addr = 0;
long lastPos = 0;
unsigned char isCalib = 0;

int servoPwm = 0;
int calPID = 0;

unsigned char sensor = 0;
unsigned int sensorValue[8];
unsigned int sensorPID[8];

unsigned int black_value[8];
unsigned int white_value[8];
unsigned int compare_value[8];

int speed_run_forward = 0;

int nut1 = 0;
int nut2 = 1450;  // SW2: Tốc độ an toàn (1400-1600) - bám cua & ô vuông cực chắc
int nut3 = 2200;  // SW3: Tốc độ thi đấu nhanh (2000-3000) - bứt tốc thẳng + tự hãm cua

int vitri = 0;
long posPID = 0;

int cnt = 0;
int cnt1 = 0;
int cnt2 = 0;
int cnt3 = 0;
int cnt4 = 0;

unsigned char pattern = 11;
unsigned char start = 0;
unsigned char trangThai = 9;

int line = 0;
int RememberLine = 0;
int lastTurnBias = -1; // Hướng xoay dự phòng gần nhất (+1 phải, -1 trái)

float kp = 1.35f;
int kd = 26;

int PIDfre = 0;

bool calibrationValid = false;
bool lostLineBeeped = false;

unsigned long obstacleSeenSince = 0;
unsigned long avoidTick = 0;
unsigned long lastAvoidFinished = 0;
unsigned long lostLineSince = 0;
unsigned long turnTick = 0;
unsigned long straightSince = 0;
unsigned long lastLoopUs = 0;
int avoidCount = 0;

unsigned long lastCounterTick = 0;
unsigned long lastCalibrationPrint = 0;
unsigned long lastLedTick = 0;
bool ledBlinkState = false;

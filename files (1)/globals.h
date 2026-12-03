#pragma once
#include <Arduino.h>
#include "config.h"

extern int addr;
extern long lastPos;
extern unsigned char isCalib;
extern int servoPwm;
extern int calPID;
extern unsigned char sensor;
extern unsigned int sensorValue[8];
extern unsigned int sensorPID[8];
extern unsigned int black_value[8];
extern unsigned int white_value[8];
extern unsigned int compare_value[8];
extern int speed_run_forward;
extern int nut1;
extern int nut2;
extern int nut3;
extern int vitri;
extern long posPID;
extern int cnt;
extern int cnt1;
extern int cnt2;
extern int cnt3;
extern int cnt4;
extern unsigned char pattern;
extern unsigned char start;
extern unsigned char trangThai;
extern int line;
extern int RememberLine;
extern int lastTurnBias;
extern float kp;
extern int kd;
extern int PIDfre;
extern bool calibrationValid;
extern bool lostLineBeeped;
extern unsigned long obstacleSeenSince;
extern unsigned long avoidTick;
extern unsigned long lastAvoidFinished;
extern unsigned long lostLineSince;
extern unsigned long turnTick;
extern unsigned long straightSince;
extern unsigned long lastLoopUs;
extern int avoidCount;
extern unsigned long lastCounterTick;
extern unsigned long lastCalibrationPrint;
extern unsigned long lastLedTick;
extern bool ledBlinkState;

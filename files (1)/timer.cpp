#include "timer.h"
#include "globals.h"

// =====================================================
// 5. TIMER CƠ SỞ
// =====================================================
void timer_init() {
  lastCounterTick = millis();
}

void updateCounters() {
  unsigned long now = millis();
  if (lastCounterTick == 0) {
    lastCounterTick = now;
    return;
  }
  while (now - lastCounterTick >= 1) {
    if (cnt < 60000) cnt++;
    if (cnt1 < 60000) cnt1++;
    lastCounterTick++;
  }
}

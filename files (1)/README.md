# Xe dò line PID – ESP32 (FPTU F-MAZESOLVING)

Xe dò line 2 bánh dùng ESP32, điều khiển PID 500Hz, 8 mắt cảm biến, có tự động né vật cản (cảm biến E18-D80NK) rồi bám line về đích.

## Cấu trúc code

| File | Chức năng |
|---|---|
| `ESP32_PID_2_BANH_NE_TRAI_16x16.ino` | `setup()`, `loop()`, `startRaceRun()` – file chính |
| `config.h` | Khai báo chân, chế độ `MODE_JUST_STOP`, toàn bộ tham số né vật cản & tốc độ |
| `globals.h / .cpp` | Biến toàn cục dùng chung |
| `sensors.h / .cpp` | Đọc 8 mắt line, lọc nhiễu, cô lập cụm vạch (`isolateCurrentLine`) |
| `pid_control.h / .cpp` | Thuật toán PID và tự điều chỉnh tốc độ (`computeAdaptiveSpeed`) |
| `line_follow.h / .cpp` | Logic bám line: cua gắt, mất line, giao lộ (`runforwardline`) |
| `obstacle.h / .cpp` | Phát hiện và né vật cản (các bước 41 → 47) |
| `calibration.h / .cpp` | Hiệu chuẩn cảm biến và lưu/đọc EEPROM |
| `motor.h / .cpp` | Điều khiển 2 động cơ (`speed_run`, `handleAndSpeed`) |
| `ui.h / .cpp` | Nút nhấn, LED RGB, còi |
| `timer.h / .cpp` | Bộ đếm mili-giây `cnt`, `cnt1` |

## Phần cứng

- Motor: `RDIR=18, RPWM=21, LDIR=17, LPWM=19`
- Nút: `SW1=14` (hiệu chuẩn / cảm biến E18), `SW2=27` (chạy an toàn), `SW3=12` (chạy nhanh)
- Cảm biến line: GPIO `36, 39, 34, 35, 32, 33, 25, 26`
- Còi `13`, LED RGB `5 / 2 / 15`

## Cách dùng

1. Mở thư mục này bằng Arduino IDE (tên thư mục phải trùng tên file `.ino`). Chọn board ESP32 (core 3.x vì dùng `ledcAttach`).
2. Nạp code, nhấn **SW1** để hiệu chuẩn (quét cảm biến qua nền trắng và line đen), nhấn **SW1** lần nữa để lưu.
3. Nhấn **SW2** để chạy chắc chắn (PWM 1450) hoặc **SW3** để chạy nhanh (PWM 2200, bứt tốc thẳng 2450).

## Tham số hay chỉnh

- `AVOID_DIR` (`config.h`): `-1` né sang trái, `1` né sang phải
- `MODE_JUST_STOP` (`config.h`): `0` né rồi chạy tiếp, `1` dừng trước vật cản
- `nut2`, `nut3` (`globals.cpp`): tốc độ SW2 / SW3
- `kp`, `kd` (`pid_control.cpp`): hệ số PID

#pragma once

// CẤU HÌNH CHIẾN THUẬT:
// 0 = TỰ ĐỘNG NÉ QUA HỘP RỒI BÁM LINE VỀ ĐÍCH!
// 1 = DỪNG LẠI AN TOÀN TRƯỚC VẬT CẢN (LẤY TRỌN ĐIỂM DỪNG ĐỖ, KHÔNG RỦI RO)
#define MODE_JUST_STOP    0

// =====================================================
// 1. KHAI BÁO CHÂN PHẦN CỨNG
// =====================================================
#define RDIR 18
#define RPWM 21
#define LDIR 17
#define LPWM 19

#define BUTTON1 14   // SW1 (lúc dừng) / Cảm biến E18-D80NK OUT (lúc chạy)
#define BUTTON2 27   // SW2: Chạy chắc chắn (1550 - bám line tối đa, né an toàn)
#define BUTTON3 12   // SW3: Chạy nhanh bứt tốc (2200 - tự tăng tốc thẳng 2450, giảm tốc vào cua)

#define BUZZER 13

#define RED 5
#define GREEN 2
#define BLUE 15

#define EEPROM_SIZE 40

// =====================================================
// 1B. THAM SỐ NÉ VẬT CẢN LIÊN TỤC (TỐI ƯU ĐA TỐC ĐỘ)
// =====================================================
#define AVOID_DIR         -1     // -1 = NÉ SANG TRÁI, 1 = NÉ SANG PHẢI

#define AV_BRAKE_PWM_LOW  -2200  // Phanh êm cho SW2 (1450) chống giật bốc đầu / bật ngược xe
#define AV_BRAKE_MS_LOW   65     // Giật phanh ngắn 65ms đủ triệt quán tính tốc độ 1450
#define AV_BRAKE_PWM_HIGH -3000  // Lực phanh vừa cho SW3 (2200+) chống lật ngược
#define AV_BRAKE_MS_HIGH  85     // Thời gian phanh cho SW3 (ms)
#define AV_BACK_PWM       -1400  // Lùi êm ái (-1400) giữ thanh 16cm áp sát mặt bạt
#define AV_BACK_MS        140    // Lùi 140ms (~5cm) tạo khoảng trống xoay an toàn

#define AV_TURN_PWM       1500   // Tốc độ xoay né ổn định
#define AV_FWD_PWM        1500   // Tốc độ tiến né ổn định

#define AV_TURN_OUT_MS    95     // Bước 41: Xoay né ~35-40 độ thoát hẳn đầu xe
#define AV_SIDE_MS        195    // Bước 42: Lệch hông rộng ~14-15cm (sân trước FINISH A cực thoáng 60cm, né dư an toàn qua gạch 10cm!)
#define AV_TURN_BACK_MS   95     // Bước 43: Nắn xe song song trục đường
#define AV_PASS_MS        260    // Bước 44: Tiến qua hẳn sườn gạch (260ms đảm bảo đuôi xe thoát sạch góc sau gạch)
#define AV_TURN_LINE_MS   95     // Bước 45: Xoay hướng đầu xe về lại đường line FINISH A
#define AV_FIND_TIMEOUT   1400   // Bước 46: Thời gian tối đa tìm lại line (ms)

#define AV_ALIGN_OUT_PWM  1250   // Bước 47: Lực bánh xoay kéo đầu xe ngậm line
#define AV_ALIGN_IN_PWM   1450   // Bước 47: Lực bánh tiến kéo đầu xe ngậm line
#define AV_ALIGN_MAX_MS   180    // Bước 47: Thời gian tối đa ép lái ngậm line (ms)

#define AV_DETECT_MS      4      // Lọc nhiễu 4ms (~2 chu kỳ) phản ứng tức thì & chống nhiễu xung
#define AV_LOCKOUT_MS     750    // Khóa E18 ngắn 750ms để NÉ VẬT CẢN LIÊN TỤC nhiều chặng!

// =====================================================
// 1C. THAM SỐ TỐC ĐỘ & ĐIỀU KHIỂN PID NÂNG CAO
// =====================================================
#define LOOP_DT_US        2000   // Chu kỳ vòng lặp chuẩn 500Hz (2ms/lần - PID cực mượt)
#define TURBO_STRAIGHT_MS 60     // Giữ thẳng >= 60ms trên SW3 sẽ kích hoạt bứt tốc
#define TURBO_MAX_PWM     2450   // Tốc độ bứt phá đoạn thẳng của SW3

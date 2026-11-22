# CO3009 - Hệ Thống Đèn Giao Thông (Traffic Light System)

Dự án thiết kế và triển khai hệ thống điều khiển đèn giao thông dựa trên vi điều khiển STM32 cho môn học **CO3009**. Hệ thống tích hợp Bộ lập lịch tác vụ hợp tác (Cooperative Scheduler), Máy trạng thái hữu hạn (FSM) đa chế độ và các vi điều khiển ngoại vi.

## 📌 Tổng Quan Dự Án
#hello
Hệ thống điều khiển đèn giao thông hỗ trợ các tính năng chính:
* **Chế độ tự động (Automatic):** Đặt thời gian chuyển đèn theo chu kỳ cố định.
* **Chế độ thủ công (Manual):** Cho phép điều khiển đèn trực tiếp bằng nút nhấn.
* **Chế độ tinh chỉnh (Tuning):** Cấu hình lại thời gian của các đèn Red, Yellow, Green.
* **Giám sát môi trường:** Đo nhiệt độ, độ ẩm thời gian thực bằng cảm biến DHT20 và hiển thị trên màn hình LCD.

## 🎯 Phần Cứng & Công Cụ Phát Triển

* **Bo mạch phần cứng:** STM32F103RB / XNUCLEO-F103RB
* **Môi trường lập trình (IDE):** STM32CubeIDE 1.7.0 (hoặc mới hơn)
* **Phần mềm mô phỏng:** Proteus VSM

## ⏱️ Cấu Hình Clock & Timer

Hệ thống sử dụng ngắt **TIM2** để tạo nhịp đếm chuẩn 10 ms cho Bộ lập lịch (Scheduler):

* **Tần số hệ thống (SYSCLK):** 64 MHz
* **Tần số TIM2 Clock:** 64 MHz
* **Bộ chia tần (Prescaler - PSC):** `6399` (Chia clock về $10 \text{ kHz}$)
* **Chu kỳ đếm (Counter Period - ARR):** `99` (Tạo ngắt mỗi $100 \times 0.1 \text{ ms} = 10 \text{ ms}$)
* **Nhịp Scheduler (Tick):** **10 ms**

## 👥 Phân Công Nhiệm Vụ Trong Nhóm

| Thành viên | Trách nhiệm chính |
| :--- | :--- |
| **Khôi** | Cấu hình bo mạch, Bộ lập lịch (Cooperative Scheduler), Bộ định thời phần mềm (Software Timer) |
| **Khánh** | Điều khiển ngoại vi (Nút nhấn, Đèn giao thông, Màn hình LCD, Cảm biến DHT20) |
| **Mạnh** | Xây dựng logic máy trạng thái FSM (Chế độ tự động, thủ công và tinh chỉnh) |

## 🌿 Quy Trình Làm Việc Với Git (Git Workflow)

Nhóm áp dụng mô hình phân nhánh Feature Branch để đảm bảo mã nguồn luôn ổn định:

* **`main`**: Nhánh chính chứa phiên bản mã nguồn hoàn chỉnh, ổn định.
* **`dev`**: Nhánh tích hợp mã nguồn chung của cả nhóm.
* **`feature/scheduler`**: Nhánh phát triển bộ lập lịch và timer phần mềm (Khôi).
* **`feature/peripherals`**: Nhánh phát triển driver nút nhấn, đèn LED, LCD, DHT20 (Khánh).
* **`feature/fsm`**: Nhánh phát triển logic các máy trạng thái FSM (Mạnh).

## 🚀 Hướng Dẫn Biên Dịch & Chạy Dự Án

1. **Tải mã nguồn (Clone):**
   ```bash
   git clone <url-cua-repository>
   ```

2. **Import vào STM32CubeIDE:**
   * Mở STM32CubeIDE.
   * Chọn `File` $\rightarrow$ `Import...` $\rightarrow$ `General` $\rightarrow$ `Existing Projects into Workspace`.
   * Trỏ đường dẫn tới thư mục dự án và nhấn **Finish**.

3. **Biên dịch & Nạp code:**
   * Nhấn `Ctrl + B` để tiến hành biên dịch (Build).
   * Lập trình trực tiếp xuống bo mạch STM32 hoặc nạp file `.hex`/`.elf` vào mạch mô phỏng Proteus.
# Phần code cho ngoại vi (Peripheral Layer - Bước 5)

Lớp ngoại vi đóng vai trò trừu tượng hóa phần cứng (HAL Wrapper), là nơi **duy nhất** được phép gọi các hàm thư viện `HAL_...` của STM32[cite: 1]. Toàn bộ các module đều được thiết kế theo hướng đối tượng (`struct`), hoạt động bất đồng bộ (non-blocking) trên nền **Scheduler O(1)** với chu kỳ tick chuẩn là **10 ms** và tuyệt đối không sử dụng `HAL_Delay()` trong vòng lặp chính[cite: 1].

---

## 1. Sơ đồ ánh xạ chân phần cứng (Hardware Pinout)

Hệ thống chạy trên bo mạch **XNUCLEO-F103RB** (tần số hệ thống `SYSCLK = 64 MHz`, `TIM2` tạo ngắt chu kỳ `10 ms` với `PSC = 6399`, `ARR = 99`) kết hợp mạch mở rộng **GROVE Shield**[cite: 1, 10, 12]:

| Thiết bị ngoại vi | Khe cắm GROVE | Chân Arduino | Chân STM32 | Chế độ cấu hình (`.ioc`) | User Label |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Đèn giao thông 1** | `D3 – D4` | D3, D4 | `PB3`, `PB5` | `GPIO_Output` (Push-Pull) | `D3`, `D4`[cite: 1, 7, 9, 12] |
| **Đèn giao thông 2** | `D5 – D6` | D5, D6 | `PB4`, `PB10` | `GPIO_Output` (Push-Pull) | `D5`, `D6`[cite: 1, 7, 9, 12] |
| **Nút nhấn 1, 2** | `D7 – D8` | D7, D8 | `PA8`, `PA9` | `GPIO_Input` (Pull-Up) | `D7`, `D8`[cite: 1, 7, 9] |
| **Nút nhấn 3, 4** | `D9 – D10` | D9, D10 | `PC7`, `PB6` | `GPIO_Input` (Pull-Up) | `D9`, `D10`[cite: 1, 7, 9, 12] |
| **LCD 1602 & DHT20** | Khe `I2C` (Đỏ) | D15 (SCL), D14 (SDA) | `PB8`, `PB9` | `I2C1` (Standard Mode 100kHz) | `I2C1_SCL`, `I2C1_SDA`[cite: 1, 7, 9] |

---

## 2. Danh sách các Module ngoại vi & Phụ trợ

| Tên Module | File phụ trách | Chi tiết thiết kế & Chức năng chính |
| :--- | :--- | :--- |
| **Software Timer** | `SoftwareTimer.h`<br>`SoftwareTimer.c` | Cung cấp tối đa `10` bộ đếm thời gian độc lập (`TimerID`) phục vụ định thời chuyển pha đèn và đếm ngược 1s[cite: 13, 20].<br>• **Cơ chế:** Quản lý mảng `TimerManager[]` với độ phân giải `BaseTick = 10 ms`[cite: 13, 20].<br>• **API chính:** `CreateTimer()`, `SetTimer()`, `SetTimer_With_duration()`, `isTimerExpired()`, `DeleteTimer()`, `TimerRun()`[cite: 20]. |
| **Button** | `button.h`<br>`button.c` | Quản lý đọc trạng thái và chống dội phím (debouncing) cho 4 nút nhấn ngoài[cite: 1, 15, 22].<br>• **Cơ chế:** Sử dụng bộ đệm dịch 3 mẫu liên tiếp (`debounce_buf[3]`), chỉ xác nhận trạng thái ổn định sau `30 ms` (3 lần quét 10 ms)[cite: 15, 22]. Hỗ trợ cơ chế Callback (`onPress` cho nhấn đơn và `onLongPress` tự động lặp lại mỗi `250 ms` khi giữ nút quá `1000 ms`)[cite: 15, 22].<br>• **API chính:** `buttonInit()`, `ButtonReading()`[cite: 22]. |
| **Traffic Light** | `TrafficLight.h`<br>`TrafficLight.c` | Đóng gói toàn bộ thông tin của một tuyến đèn vào `struct TrafficLight` (chân GPIO, thời gian Đỏ–Vàng–Xanh, bộ đếm ngược `counter`, trạng thái hiện tại)[cite: 21].<br>• **Cơ chế:** Dùng bảng tra ánh xạ 2 bit (`STATE_PIN_MAP`) để xuất tổ hợp tín hiệu điều khiển 4 trạng thái (`OFF`, `RED`, `AMBER`, `GREEN`).<br>• **API chính:** `Traffic_Init()`, `Traffic_ChangeState()`, `Traffic_SetTime()`, `Traffic_UpdateCounter()`[cite: 21]. |
| **LCD I2C** | `lcd.h`<br>`lcd.c` | Điều khiển màn hình LCD 16x2 qua module mở rộng I2C PCF8574 (địa chỉ 7-bit `0x27`)[cite: 1, 18].<br>• **Cơ chế:** Giao tiếp chế độ 4-bit, tách mỗi byte lệnh/dữ liệu thành 2 nibble cao/thấp kèm xung chốt `EN` và duy trì đèn nền (`Backlight`)[cite: 11].<br>• **API chính:** `LCD_Init()`, `LCD_Clear()`, `LCD_SetCursor()`, `LCD_PrintString()`[cite: 18]. |
| **DHT20** | `dht20.h`<br>`dht20.c` | Đọc dữ liệu nhiệt độ và độ ẩm từ cảm biến DHT20 qua bus I2C1 (địa chỉ 7-bit `0x38`)[cite: 1, 23].<br>• **Cơ chế:** Thiết kế dạng máy trạng thái 2 pha bất đồng bộ để không dùng `HAL_Delay(80)`[cite: 1, 16]:<br>  - *Pha 0:* Gửi lệnh kích đo `{0xAC, 0x33, 0x00}`[cite: 16].<br>  - *Pha 1 (ở chu kỳ gọi sau):* Đọc 7 byte dữ liệu, kiểm tra bit bận và giải mã 20-bit raw data sang giá trị thực (`float`)[cite: 16].<br>• **API chính:** `DHT20_Init()`, `DHT20_ReadTask()`, `DHT20_GetTemperature()`, `DHT20_GetHumidity()`[cite: 23]. |
| **Global Manager** | `global.h`<br>`global.c` | Lớp trung gian khởi tạo toàn bộ đối tượng ngoại vi (`lane1`, `lane2`, `buttons[]`, `timer_traffic`, `timer_1s`) và cung cấp các hàm giao tiếp mức cao sạch lệnh `HAL_` cho lớp Máy trạng thái (FSM) sử dụng[cite: 1, 17, 24].<br>• **API chính:** `Global_Periprals_Init()`, `Global_ButtonReadAll()`, `Global_IsButtonPressed()`[cite: 24]. |

---

## 3. Hướng dẫn tích hợp vào Scheduler & Máy trạng thái (FSM)

Để hệ thống vận hành đồng bộ, module `main.c` và lớp `FSM` cần gọi các hàm theo đúng quy chuẩn sau:

1. **Khởi tạo hệ thống (gọi 1 lần trong `main()` trước vòng lặp `while(1)`):**
   ```c
   SCH_Init();
   Global_Periprals_Init(&hi2c1); // Khởi tạo Timer, Button, Đèn, LCD, DHT20
   HAL_TIM_Base_Start_IT(&htim2); // Kích hoạt ngắt 10ms cho Scheduler

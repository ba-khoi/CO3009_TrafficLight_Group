# CO3009 - Hệ Thống Điều Khiển Đèn Giao Thông (Traffic Light System)

Dự án thiết kế và triển khai hệ thống điều khiển đèn giao thông ngã tư (2 tuyến) dựa trên vi điều khiển **STM32** cho môn học **CO3009 (Vi xử lý - Vi điều khiển)**. Hệ thống được xây dựng theo kiến trúc phân lớp, kết hợp **Bộ lập lịch tác vụ hợp tác O(1)**, **Máy trạng thái hữu hạn** đa chế độ và giám sát môi trường thời gian thực.

---

## Tổng Quan & Chức Năng Hệ Thống

Hệ thống điều khiển giao thông tại nút giao 2 tuyến đường (`Lane 1` và `Lane 2`) hoàn toàn bất đồng bộ (non-blocking, không sử dụng `HAL_Delay()`), hỗ trợ 3 chế độ hoạt động chính cùng khả năng giám sát môi trường:

* **Chế độ Tự động (Automatic Mode):**
  * Vận hành chu kỳ đèn giao thông 4 pha tiêu chuẩn: `Đỏ 1 - Xanh 2` $\rightarrow$ `Đỏ 1 - Vàng 2` $\rightarrow$ `Xanh 1 - Đỏ 2` $\rightarrow$ `Vàng 1 - Đỏ 2`.
  * Tự động đếm ngược thời gian từng giây (`1s`) và đồng bộ hóa thời gian chuyển pha chính xác.
* **Chế độ Thủ công (Manual Mode):**
  * Kế thừa nguyên trạng thái đèn đang hiển thị khi chuyển từ chế độ Tự động sang (tránh nhảy đèn đột ngột gây mất an toàn).
  * Cho phép người vận hành chủ động chuyển tiếp từng pha đèn theo vòng tuần hoàn thông qua nút nhấn `BTN_NEXT`.
* **Chế độ Tinh chỉnh (Tuning Mode):**
  * Cho phép cấu hình trực tiếp thời gian sáng (tính bằng giây) của từng loại đèn: **Đỏ (Red)**, **Vàng (Amber)** và **Xanh (Green)**.
  * Cảnh báo trực quan bằng cách nhấp nháy đèn Vàng trên cả 2 tuyến với chu kỳ `500 ms` (`1 Hz`).
  * **Cơ chế kiểm tra ràng buộc an toàn:** Chỉ cho phép lưu cấu hình và quay về chế độ Tự động khi thỏa mãn quy tắc giao thông $T_{\text{Red}} = T_{\text{Green}} + T_{\text{Amber}}). Nếu sai lệch, màn hình LCD sẽ cảnh báo lỗi `ERR: R != G+A` trong `2 giây`.
* **Giám sát môi trường & Hiển thị LCD 16x2:**
  * Đo nhiệt độ và độ ẩm không khí thời gian thực qua cảm biến **DHT20**.
  * Tối ưu hóa tốc độ ghi màn hình LCD bằng cơ chế đệm dòng (chỉ cập nhật những dòng có nội dung thay đổi mỗi `250 ms`).
---
## Giao Diện Điều Khiển & Hiển Thị LCD

### 1. Chức năng các nút nhấn
Hệ thống sử dụng 4 nút nhấn vật lý (chống dội phím bằng bộ đệm dịch 3 mẫu trong `30 ms`, hỗ trợ nhấn giữ tự động lặp lại mỗi `250 ms` sau `1000 ms`):
* **`BTN_MODE` (Nút 1):** Chuyển đổi tuần hoàn giữa các chế độ: `AUTOMATIC` $\rightarrow$ `MANUAL` $\rightarrow$ `TUNING` $\rightarrow$ `AUTOMATIC` (kèm xác nhận lưu cấu hình ở chế độ Tuning).
* **`BTN_NEXT` (Nút 2):**
  * Trong chế độ *Manual*: Chuyển sang pha đèn kế tiếp.
  * Trong chế độ *Tuning*: Chuyển đổi qua lại giữa các thông số đang chỉnh (`RED` $\rightarrow$ `AMBER` $\rightarrow$ `GREEN`).
* **`BTN_UP` (Nút 3):** Tăng giá trị thời gian đèn đang chọn thêm `1 giây` (trong chế độ Tuning).
* **`BTN_DOWN` (Nút 4):** Giảm giá trị thời gian đèn đang chọn đi `1 giây` (trong chế độ Tuning).

### 2. Bố cục hiển thị trên màn hình LCD 16x2
Ký hiệu trạng thái đèn: `R` (Đỏ), `A` (Vàng), `G` (Xanh), `-` (Tắt).

| Chế độ | Dòng 1 (Trạng thái & Đếm ngược) | Dòng 2 (Môi trường / Thông số) |
| :--- | :--- | :--- |
| **Automatic** | `AUTO 1:R05 2:G03` | `T:28.5C H:65.2% ` |
| **Manual** | `MAN  1:R   2:G  ` | `T:28.5C H:65.2% ` |
| **Tuning (Bình thường)** | `TUNE RED   = 05 ` | `R05 A02 G03     ` |
| **Tuning (Lỗi ràng buộc)** | `TUNE RED   = 06 ` | `ERR: R != G+A   ` |

---

## Phần Cứng & Cấu Hình Hệ Thống

### 1. Môi trường phát triển
* **Vi điều khiển / Kit:** STM32F103RB / XNUCLEO-F103RB kết hợp mạch mở rộng **GROVE Shield**.
* **IDE & Trình biên dịch:** STM32CubeIDE 1.7.0 .
* **Mô phỏng:** Proteus.

### 2. Cấu hình Clock & Timer Ngắt Hệ Thống
Hệ thống sử dụng **TIM2** làm nhịp thời gian chuẩn (`Base Tick = 10 ms`) cho Bộ lập lịch tác vụ:
* **Tần số hệ thống (SYSCLK):** `64 MHz`
* **Tần số cấp cho TIM2:** `64 MHz`
* **Prescaler (PSC):** `6399` (Chia tần số về $10 \text{ kHz}$, tương ứng $0.1 \text{ ms/tick}$)
* **Counter Period (ARR):** `99` (Tạo ngắt tràn mỗi $100 \times 0.1 \text{ ms} = 10 \text{ ms}$)

### 3. Sơ đồ ánh xạ chân phần cứng (Hardware Pinout)

| Thiết bị ngoại vi | Khe cắm GROVE | Chân Arduino | Chân STM32 | Chế độ cấu hình (`.ioc`) | User Label |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Đèn giao thông 1** | `D3 – D4` | D3, D4 | `PB3`, `PB5` | `GPIO_Output` (Push-Pull) | `D3`, `D4` |
| **Đèn giao thông 2** | `D5 – D6` | D5, D6 | `PB4`, `PB10` | `GPIO_Output` (Push-Pull) | `D5`, `D6` |
| **Nút nhấn 1, 2** | `D7 – D8` | D7, D8 | `PA8`, `PA9` | `GPIO_Input` (Pull-Up) | `D7`, `D8` |
| **Nút nhấn 3, 4** | `D9 – D10` | D9, D10 | `PC7`, `PB6` | `GPIO_Input` (Pull-Up) | `D9`, `D10` |
| **LCD 1602 & DHT20** | Khe `I2C` (Đỏ) | D15 (SCL), D14 (SDA) | `PB8`, `PB9` | `I2C1` (Standard Mode 100kHz) | `I2C1_SCL`, `I2C1_SDA` |

---

## Kiến Trúc Phần Mềm & Các Module Chính

Kiến trúc phần mềm chia thành 3 tầng rõ rệt: **Lớp Ngoại Vi (Peripheral Layer)** $\rightarrow$ **Lớp Quản Lý Trung Gian (Global Layer)** $\rightarrow$ **Lớp Ứng Dụng (Application / FSM & Display)**. Chỉ duy nhất Lớp Ngoại Vi được phép gọi trực tiếp thư viện `HAL_` của STM32.

### 1. Lớp Ứng dụng: Máy trạng thái (FSM) & Hiển thị
* **`fsm_automatic.h / .c`:** Quản lý vòng đời và chuyển pha tự động (`INIT_FSM_AUTOMATIC`, `RED1_GREEN2`, `RED1_AMBER2`, `GREEN1_RED2`, `AMBER1_RED2`) dựa trên `timer_traffic` và cập nhật bộ đếm mỗi giây qua `timer_1s`.
* **`fsm_manual.h / .c`:** Đồng bộ trạng thái đèn hiện tại (`INIT_FSM_MANUAL`) và xử lý chuyển pha thủ công (`RED1_GREEN2_MAN` $\rightarrow$ `AMBER1_RED2_MAN`) theo sự kiện nhấn `BTN_NEXT`.
* **`fsm_tuning.h / .c`:** Quản lý biến nháp cấu hình thời gian (`draft`), điều khiển nháy đèn vàng (`timer_blink`), xử lý tăng/giảm giá trị (`TUNING_RED`, `TUNING_AMBER`, `TUNING_GREEN`) và kiểm tra điều kiện $R = G + A$ trước khi lưu.
* **`display.h / .c`:** Định dạng chuỗi hiển thị 16 ký tự cho từng chế độ và cập nhật lên LCD thông qua `display_run()`.

### 2. Lớp Ngoại vi & Phụ trợ (Peripheral & Middleware Layer)
* **`SoftwareTimer.h / .c`:** Quản lý tối đa `10` bộ định thời độc lập (`TimerID`) với độ phân giải `10 ms` phục vụ chuyển pha đèn, đếm ngược 1s và nháy đèn cảnh báo.
* **`button.h / .c`:** Đọc và chống dội phím 4 nút nhấn bằng bộ đệm dịch 3 mẫu liên tiếp (`30 ms`), hỗ trợ callback `onPress` và `onLongPress`.
* **`TrafficLight.h / .c`:** Đóng gói đối tượng tuyến đèn (`struct TrafficLight`) gồm chân GPIO, thời gian Đỏ–Vàng–Xanh và bộ đếm ngược; dùng bảng ánh xạ 2-bit (`STATE_PIN_MAP`) để xuất tín hiệu 4 trạng thái (`OFF`, `RED`, `AMBER`, `GREEN`).
* **`lcd.h / .c`:** Giao tiếp màn hình LCD 16x2 qua module I2C PCF8574 (địa chỉ 7-bit `0x27`) ở chế độ 4-bit.
* **`dht20.h / .c`:** Đọc dữ liệu cảm biến DHT20 qua I2C1 (địa chỉ 7-bit `0x38`) bằng máy trạng thái 2 pha bất đồng bộ (Pha 0 gửi lệnh kích đo `0xAC`, Pha 1 đọc và giải mã 20-bit dữ liệu thô sang `float`).
* **`global.h / .c`:** Khởi tạo toàn bộ tài nguyên hệ thống (`Global_Periprals_Init`) và cung cấp API giao tiếp sạch lệnh `HAL_` cho lớp FSM.

---

## Sơ Đồ Luồng Chuyển Trạng Thái (FSM Diagram)

```text
                  +-----------------------+
                  |  INIT_FSM_AUTOMATIC   |
                  +-----------+-----------+
                              |
                              v
                 +-------------------------+
                 |   AUTOMATIC MODE        |
                 | (RED1_GREEN2 -> ... ->  |
                 |  AMBER1_RED2)           |
                 +------------+------------+
                              | BTN_MODE
                              v
                 +-------------------------+
                 |    MANUAL MODE          |
                 | (Chuyển pha bằng        |
                 |  nút BTN_NEXT)          |
                 +------------+------------+
                              | BTN_MODE
                              v
                 +-------------------------+
                 |    TUNING MODE          |
                 | (TUNING_RED <-> AMBER   |
                 |  <-> GREEN)             |
                 +------------+------------+
                              | BTN_MODE (Nếu R == G + A hợp lệ)
                              +----------------------------------> Quay lại INIT_FSM_AUTOMATIC
```
## Phân Công Nhiệm Vụ Trong Nhóm

| Thành viên | Trách nhiệm chính |
| :--- | :--- |
| **Khôi** | Cấu hình bo mạch, Bộ lập lịch (Cooperative Scheduler), Bộ định thời phần mềm (Software Timer) |
| **Khánh** | Điều khiển ngoại vi (Nút nhấn, Đèn giao thông, Màn hình LCD, Cảm biến DHT20) |
| **Mạnh** | Xây dựng logic máy trạng thái FSM (Chế độ tự động, thủ công và tinh chỉnh) |

## Quy Trình Làm Việc Với Git

Nhóm áp dụng mô hình phân nhánh Feature Branch để đảm bảo mã nguồn luôn ổn định:

* **`main`**: Nhánh chính chứa phiên bản mã nguồn hoàn chỉnh, ổn định.
* **`dev`**: Nhánh tích hợp mã nguồn chung của cả nhóm.
* **`feature/scheduler`**: Nhánh phát triển bộ lập lịch và timer phần mềm (Khôi).
* **`feature/peripherals`**: Nhánh phát triển driver nút nhấn, đèn LED, LCD, DHT20 (Khánh).
* **`feature/fsm`**: Nhánh phát triển logic các máy trạng thái FSM (Mạnh).

## Cấu trúc thư mục

CO3009_TrafficLight_Group/
├── .cproject
├── .gitignore
├── .mxproject
├── .project
├── CO3009_TrafficLight.ioc
├── README.md
├── STM32F103RBTX_FLASH.ld
│
├── Core/
│   ├── Inc/
│   │   ├── main.h
│   │   ├── scheduler.h
│   │   ├── SoftwareTimer.h
│   │   ├── button.h
│   │   ├── TrafficLight.h
│   │   ├── dht20.h
│   │   ├── lcd.h
│   │   ├── display.h
│   │   ├── global.h
│   │   ├── fsm_automatic.h
│   │   ├── fsm_manual.h
│   │   ├── fsm_tuning.h
│   │   ├── stm32f1xx_hal_conf.h
│   │   └── stm32f1xx_it.h
│   │
│   ├── Src/
│   │   ├── main.c
│   │   ├── scheduler.c
│   │   ├── SoftwareTimer.c
│   │   ├── button.c
│   │   ├── TrafficLight.c
│   │   ├── dht20.c
│   │   ├── lcd.c
│   │   ├── display.c
│   │   ├── global.c
│   │   ├── fsm_automatic.c
│   │   ├── fsm_manual.c
│   │   ├── fsm_tuning.c
│   │   ├── stm32f1xx_hal_msp.c
│   │   ├── stm32f1xx_it.c
│   │   ├── system_stm32f1xx.c
│   │   ├── syscalls.c
│   │   └── sysmem.c
│   │
│   └── Startup/
│       └── startup_stm32f103rbtx.s
│
└── Drivers/
    ├── CMSIS/
    │   ├── Device/ST/STM32F1xx/Include/
    │   └── Include/
    │
    └── STM32F1xx_HAL_Driver/
        ├── Inc/
        └── Src/

## Cách Build và nạp firmware

### Yêu cầu
- STM32CubeIDE 1.7.0
- STM32CubeProgrammer
- Board XNUCLEO-F103RB
- ST-LINK và cáp USB
- Các module ngoại vi kết nối theo bảng Hardware Pinout

### Build

1. Clone repository:
   git clone https://github.com/ba-khoi/CO3009_TrafficLight_Group.git

2. Mở STM32CubeIDE 1.7.0.
3. Chọn File > Import > General > Existing Projects into Workspace.
4. Chọn thư mục repository vừa clone.
5. Bỏ chọn Copy projects into workspace nếu có.
6. Nhấn Finish.
7. Chọn Project > Build Project.
8. Kiểm tra Build hoàn tất và không có lỗi.

### Nạp firmware bằng STM32CubeProgrammer

1. Kết nối board với máy tính qua ST-LINK.
2. Mở STM32CubeProgrammer.
3. Chọn ST-LINK và nhấn Connect.
4. Chọn firmware .hex được tạo sau Build.
5. Nhấn Start Programming.
6. Reset board và quan sát hoạt động.

## Khởi động và vận hành

1. Kết nối hai module đèn giao thông, bốn nút nhấn, LCD và DHT20 theo bảng Hardware Pinout.
2. Cấp nguồn và reset board.
3. Hệ thống khởi động ở chế độ Automatic.
4. Nhấn BTN_MODE để chuyển chế độ.
5. Trong Manual, nhấn BTN_NEXT để chuyển pha.
6. Trong Tuning, dùng BTN_NEXT để chọn thông số, BTN_UP/BTN_DOWN để tăng giảm.
7. Chỉ lưu cấu hình khi thỏa mãn R = G + A.
8. Quan sát trạng thái đèn và thông tin trên LCD.

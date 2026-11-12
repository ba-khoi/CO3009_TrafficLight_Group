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

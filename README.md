# Hardware & Embedded Systems Portfolio
**Ứng viên:** Đinh Sỹ Trường | **Chuyên ngành:** Công nghệ Kỹ thuật Điện tử – Viễn thông (ĐH Công nghiệp Hà Nội)  
**Kỹ năng chính:** Thiết kế Schematic & PCB 2–4 lớp (Altium Designer), Hàn khò linh kiện SMD/THT, Đo kiểm & Debug phần cứng (Oscilloscope, VOM), Lập trình nhúng (STM32, ESP32, Arduino).

---

## 1. Industrial Data Logger & Gateway (10/2026 – 11/2026)
* **Vai trò:** Thiết kế phần cứng (Schematic & PCB Layout).
* **Mô tả:** Bo mạch 2 lớp thu thập dữ liệu cảm biến và chuyển đổi giao tiếp truyền thông công nghiệp. Tích hợp đồng hồ thời gian thực DS3231, lưu trữ thẻ nhớ MicroSD (SPI), chuẩn truyền thông RS485 và cổng USB Type-C.
* **Công nghệ:** Altium Designer, STM32F103C8T6, RS485 (SP3485), DS3231, MicroSD (SPI), USB Type-C.
* **Hình ảnh thiết kế:**

![Data Logger 3D Front](Hardware-Portfolio/images/Industrial-DataLogger-Gateway-STM32/anh_3d_truoc.png)
![Data Logger 3D Back](Hardware-Portfolio/images/Industrial-DataLogger-Gateway-STM32/anh_3d_sau.png)
![Data Logger 2D Top](Hardware-Portfolio/images/Industrial-DataLogger-Gateway-STM32/anh_2d_top.png)
![Data Logger 2D Bottom](Hardware-Portfolio/images/Industrial-DataLogger-Gateway-STM32/anh_2d_bottom.png)

---

## 2. ZigBee Wireless Monitoring & Control System (5/2026 – 6/2026)
* **Vai trò:** Thiết kế mạch & Lập trình Firmware.
* **Mô tả:** Thiết kế hoàn chỉnh 2 bo mạch phát và nhận giao tiếp không dây qua sóng ZigBee; thu thập dữ liệu nhiệt độ, độ ẩm, ánh sáng và điều khiển thiết bị chấp hành (đèn, động cơ).
* **Công nghệ:** Altium Designer, Arduino, ZigBee, DHT22, LCD I2C, C/C++.
* **Hình ảnh thiết kế & Sản phẩm:**

### Bo mạch Phát (Transmitter)
![ZigBee Trans 3D Front](Hardware-Portfolio/images/ZigBee-Wireless-Monitoring-Control/Trans/3D_truoc.png)
![ZigBee Trans 3D Back](Hardware-Portfolio/images/ZigBee-Wireless-Monitoring-Control/Trans/3D_sau.png)
![ZigBee Trans 2D](Hardware-Portfolio/images/ZigBee-Wireless-Monitoring-Control/Trans/2D.png)

### Bo mạch Nhận (Receiver)
![ZigBee Receive 3D Front](Hardware-Portfolio/images/ZigBee-Wireless-Monitoring-Control/recieve/3D_truoc.png)
![ZigBee Receive 3D Back](Hardware-Portfolio/images/ZigBee-Wireless-Monitoring-Control/recieve/3D_sau.png)
![ZigBee Receive 2D](Hardware-Portfolio/images/ZigBee-Wireless-Monitoring-Control/recieve/2D.png)

### Sản phẩm hoàn thiện thực tế
![ZigBee Real 1](Hardware-Portfolio/images/ZigBee-Wireless-Monitoring-Control/anh_mach_thuc_te/1.jpg)
![ZigBee Real 2](Hardware-Portfolio/images/ZigBee-Wireless-Monitoring-Control/anh_mach_thuc_te/2.jpg)
![ZigBee Real 3](Hardware-Portfolio/images/ZigBee-Wireless-Monitoring-Control/anh_mach_thuc_te/3.jpg)
![ZigBee Real 4](Hardware-Portfolio/images/ZigBee-Wireless-Monitoring-Control/anh_mach_thuc_te/4.jpg)

---

## 3. Smart Air Purifier (12/2025 – 1/2026)
* **Vai trò:** Thiết kế mạch & Lập trình Firmware.
* **Mô tả:** Hệ thống lọc không khí sử dụng vi điều khiển Arduino đọc cảm biến bụi, điều khiển tốc độ quạt không chổi than (BLDC) và hiển thị thông số chất lượng không khí trên màn hình LCD.
* **Công nghệ:** Arduino, BLDC Motor, Dust Sensor, LCD I2C, C/C++.
* **Hình ảnh dự án:**

![Air Purifier 3D Front](Hardware-Portfolio/images/Smart-Air-Purifier-Arduino/anh_3d_truoc.png.png)
![Air Purifier 3D Back](Hardware-Portfolio/images/Smart-Air-Purifier-Arduino/anh_3d_sau.png.png)
![Air Purifier 2D](Hardware-Portfolio/images/Smart-Air-Purifier-Arduino/anh_2d.png.png)

---

## 4. Smart Sweeping Robot (3/2026)
* **Vai trò:** Lập trình hệ thống điều khiển.
* **Mô tả:** Lập trình điều khiển xe quét rác thông minh sử dụng ESP32-S3 kết nối tay cầm PS2, điều khiển đồng bộ cơ cấu di chuyển, chổi quét, xúc và nâng/hạ.
* **Công nghệ:** ESP32-S3, UART, GPIO, PWM, PS2 Controller, Motor Driver, C/C++.
* **Hình ảnh dự án:**

![Sweeping Robot 1](Hardware-Portfolio/images/Smart-Sweeping-Robot-ESP32S3/Hình%205.jpg)
![Sweeping Robot 2](Hardware-Portfolio/images/Smart-Sweeping-Robot-ESP32S3/Hình%208.jpg)
![Sweeping Robot 3](Hardware-Portfolio/images/Smart-Sweeping-Robot-ESP32S3/Hình%209.jpg)
![Sweeping Robot 4](Hardware-Portfolio/images/Smart-Sweeping-Robot-ESP32S3/Hình%2012.jpg)
![Sweeping Robot 5](Hardware-Portfolio/images/Smart-Sweeping-Robot-ESP32S3/Hình%2013.jpg)

---

## 5. Remote-Controlled Robotic Arm Car (11/2025)
* **Vai trò:** Thiết kế mạch & Lập trình điều khiển.
* **Mô tả:** Xe robot gắp đồ vật điều khiển từ xa qua tay cầm PS2, điều khiển động cơ di chuyển kết hợp cơ cấu cánh tay và kẹp gắp bằng động cơ bước (Stepper Motor).
* **Công nghệ:** Arduino, PS2 Controller, Stepper Motor, GPIO, PWM, C/C++.
* **Hình ảnh dự án:**

![Robotic Arm 3D Front](Hardware-Portfolio/images/Remote-Controlled-Robotic-Arm-Car/anh_3D_truoc.png)
![Robotic Arm 3D Back](Hardware-Portfolio/images/Remote-Controlled-Robotic-Arm-Car/anh_3D_sau.png)
![Robotic Arm 2D](Hardware-Portfolio/images/Remote-Controlled-Robotic-Arm-Car/anh_2D.png)
![Robotic Arm Real](Hardware-Portfolio/images/Remote-Controlled-Robotic-Arm-Car/anh_xegapdovat.jpg)

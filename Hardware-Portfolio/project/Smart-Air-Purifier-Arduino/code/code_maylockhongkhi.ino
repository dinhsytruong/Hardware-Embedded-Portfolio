#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <SPI.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===== KHAI BÁO CHÂN (PINS) =====
#define LED_PIN     3      
#define SENSOR_PIN  A0     
#define CS_PIN      10     

#define BTN_MODE    2      
#define BTN_UP      4      
#define BTN_DOWN    5      

// ===== GIỚI HẠN AN TOÀN DAC & NGƯỠNG BỤI =====
#define DAC_MIN     1500   // ~1.8V (Mức 1 - Gió êm)
#define DAC_MID     2183   // ~2.6V (Mức 2 - Gió vừa)
#define DAC_MAX     2866   // ~3.5V (Mức 3 - Gió mạnh)

const float dangerThreshold = 0.15; // Ngưỡng hiển thị chữ DANGER

// ===== BIẾN HỆ THỐNG =====
int systemMode = 0;        // 0: AUTO, 1: MANUAL
int manualLevel = 1;       // Cấp độ gió chỉnh tay (1, 2, 3)
int dacOutput = 1500;      // Giá trị xuất ra DAC
float dustDensity = 0;     // Nồng độ bụi (mg/m3)

// ===== HÀM XUẤT ĐIỆN ÁP DAC =====
void setDAC(uint16_t value) {
  digitalWrite(CS_PIN, LOW);
  SPI.transfer(0x30 | ((value >> 8) & 0x0F));
  SPI.transfer(value & 0xFF);
  digitalWrite(CS_PIN, HIGH);
}

  // ===== HÀM SETUP =====
  void setup() {
    Serial.begin(9600);
    
    // Khởi tạo chân ngõ ra/vào
    pinMode(CS_PIN, OUTPUT);
    digitalWrite(CS_PIN, HIGH);
    SPI.begin();
    
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, HIGH);
    
  // Dùng điện trở kéo lên nội bộ cho nút nhấn
  pinMode(BTN_MODE, INPUT_PULLUP);
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);

  // Khởi tạo LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print(" AIR PURIFIER ");
  lcd.setCursor(0, 1);
  lcd.print(" Starting up...");
  
  // ==== KICKSTART: Mồi dòng khởi động quạt ====
  setDAC(2200); 
  delay(600);   
  setDAC(1500); 
  
  lcd.clear();  
}

// ===== VÒNG LẶP CHÍNH =====
void loop() {

  // 1. ĐỌC NÚT NHẤN CHUYỂN CHẾ ĐỘ
  if (digitalRead(BTN_MODE) == LOW) {
    delay(250); 
    if (systemMode == 0) systemMode = 1;
    else systemMode = 0;
    lcd.clear(); 
  }

  // 2. ĐỌC CẢM BIẾN BỤI SHARP
  digitalWrite(LED_PIN, LOW);
  delayMicroseconds(280);
  int adcValue = analogRead(SENSOR_PIN);
  delayMicroseconds(40);
  digitalWrite(LED_PIN, HIGH);

  float voltage = adcValue * (5.0 / 1024.0);
  dustDensity = (voltage - 0.6) * 0.17;
  if (dustDensity < 0) dustDensity = 0;

  // 3. LOGIC ĐIỀU KHIỂN QUẠT (Thuật toán 3 cấp độ)
  if (systemMode == 0) {
    // ---- CHẾ ĐỘ AUTO ----
    if (dustDensity > 0.10) {
      dacOutput = DAC_MAX; // Mức 3
    } 
    else if (dustDensity < 0.085 && dustDensity > 0.07) {
      dacOutput = DAC_MID; // Mức 2
    }
    else if (dustDensity < 0.05) {
      dacOutput = DAC_MIN; // Mức 1
    }
    // Nếu nằm trong vùng Hysteresis, dacOutput giữ nguyên giá trị cũ
  } 
  else {
    // ---- CHẾ ĐỘ MANUAL ----
    if (digitalRead(BTN_UP) == LOW) {
      delay(200); 
      if (manualLevel < 3) manualLevel++;
    }
    if (digitalRead(BTN_DOWN) == LOW) {
      delay(200); 
      if (manualLevel > 1) manualLevel--;
    }

    if (manualLevel == 1) dacOutput = DAC_MIN;
    if (manualLevel == 2) dacOutput = DAC_MID;
    if (manualLevel == 3) dacOutput = DAC_MAX;
  }

  // 4. XUẤT ĐIỆN ÁP RA QUẠT
  setDAC(dacOutput);

  // 5. HIỂN THỊ LÊN MÀN HÌNH LCD
  lcd.setCursor(0, 0);
  
  if (systemMode == 0) {
    // Hiển thị cho AUTO
    lcd.print("Dust:");
    lcd.print(dustDensity, 2); 
    lcd.print(" mg   ");

    lcd.setCursor(0, 1);
    if (dustDensity >= dangerThreshold) {
      lcd.print("Auto: DANGER  ");
    } else {
      lcd.print("Auto: SAFE    ");
    }
  } 
  else {
    // Hiển thị cho MANUAL
    lcd.print("MANUAL MODE   ");

    lcd.setCursor(0, 1);
    lcd.print("Level: ");
    lcd.print(manualLevel);
    lcd.print("       ");
  }

  // 6. ĐỘ TRỄ VÒNG LẶP
  // Giúp số liệu trên LCD không bị nháy liên tục và vi điều khiển không bị quá tải
  delay(200); 
}
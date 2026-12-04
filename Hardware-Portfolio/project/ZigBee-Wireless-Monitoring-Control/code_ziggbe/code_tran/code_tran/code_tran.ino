#include <Wire.h>
#include <BH1750.h>
#include <DHT.h>

#define DHTPIN A1
#define DHTTYPE DHT22

#define BTN_LED     2
#define BTN_MOTOR   3

#define LED_STATUS  LED_BUILTIN

DHT dht(DHTPIN, DHTTYPE);
BH1750 lightMeter;

bool led_state = false;
bool motor_state = false;

bool led_auto = true;
bool motor_auto = true;

unsigned long led_press_time = 0;
unsigned long motor_press_time = 0;

bool led_long_press = false;
bool motor_long_press = false;

bool last_led = HIGH;
bool last_motor = HIGH;

unsigned long lastLedPress = 0;
unsigned long lastMotorPress = 0;

void blinkLED(int times)
{
    for(int i = 0; i < times; i++)
    {
        digitalWrite(LED_STATUS, HIGH);
        delay(200);

        digitalWrite(LED_STATUS, LOW);
        delay(200);
    }
    delay(300);
}

void setup()
{
    pinMode(LED_STATUS, OUTPUT);
    blinkLED(1);
    Serial.begin(9600);
    // DHT22
    dht.begin();
    delay(3000);
    blinkLED(2);
    // BH1750
    Wire.begin();      
    lightMeter.begin();
    blinkLED(3);

    pinMode(BTN_LED, INPUT_PULLUP);
    pinMode(BTN_MOTOR, INPUT_PULLUP);

    blinkLED(4);
}

void loop()
{
    // Đọc DHT22
    float humidity = dht.readHumidity();
    delay(100);

    float temperature = dht.readTemperature();
    delay(100);

    // Đọc BH1750
    float lux = lightMeter.readLightLevel();
    // Kiểm tra lỗi DHT22
    
    if(isnan(temperature) || isnan(humidity))
    {
        blinkLED(5);   // báo lỗi DHT22
        temperature = 0;
        humidity = 0;
    }
    // Kiểm tra lỗi BH1750
    if(lux < 0)
    {
        blinkLED(6);   // báo lỗi BH1750
        lux = 0;
    }
    // Nút đèn
    bool current_led = digitalRead(BTN_LED);

    // nhấn xuống
    if(last_led == HIGH && current_led == LOW)
    {
        led_press_time = millis();
    }
    // nhả nút
    if(last_led == LOW && current_led == HIGH && millis() - lastLedPress > 300)
    {
        lastLedPress = millis();
        if(millis() - led_press_time > 2000)
        {
            // giữ 2 giây => AUTO
            led_auto = true;
        }
        else
        {
            // nhấn ngắn => MANUAL + đổi trạng thái
            led_auto = false;
            led_state = !led_state;
        }
    }

    last_led = current_led;
    // Nút quạt
    bool current_motor = digitalRead(BTN_MOTOR);
    // bắt đầu nhấn
    if(last_motor == HIGH && current_motor == LOW)
    {
        motor_press_time = millis();
    }

    // nhả nút
    if(last_motor == LOW && current_motor == HIGH && millis() - lastMotorPress > 300)
    {
        lastMotorPress = millis();
        if(millis() - motor_press_time > 2000)
        {
            // giữ 2 giây => AUTO
            motor_auto = true;
        }
        else
        {
            // nhấn ngắn => MANUAL + đổi trạng thái
            motor_auto = false;
            motor_state = !motor_state;
        }
    }

    last_motor = current_motor;

    // Gửi dữ liệu qua Zigbee
    Serial.print("T:");
    Serial.print(temperature,1);

    Serial.print(",H:");
    Serial.print(humidity,1);

    Serial.print(",L:");
    Serial.print((int)lux);

    Serial.print(",LED:");
    Serial.print(led_state);

    Serial.print(",MOTOR:");
    Serial.print(motor_state);

    Serial.print(",LA:");
    Serial.print(led_auto);

    Serial.print(",MA:");
    Serial.println(motor_auto);

    // Báo gửi thành công
    digitalWrite(LED_STATUS, HIGH);
    delay(100);
    digitalWrite(LED_STATUS, LOW);

    delay(50);
}
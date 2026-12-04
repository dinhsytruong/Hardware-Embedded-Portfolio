#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define RELAY_LED     2
#define MOSFET_LED    5

#define FAN_IN1       6
#define FAN_IN2       9
#define FAN_IN3       10
#define FAN_IN4       11

#define STATUS_LED    13

LiquidCrystal_I2C lcd(0x27,16,2);

String rxData = "";

float temp = 0;
float hum = 0;
int lux = 0;
int led_cmd = 0;
int motor_cmd = 0;

bool led_auto = true;
bool motor_auto = true;

bool tempWarning = false;
bool humWarning = false;

unsigned long warningTime = 0;

void blinkLED(int n)
{
    for(int i=0;i<n;i++)
    {
        digitalWrite(STATUS_LED,HIGH);
        delay(100);
        digitalWrite(STATUS_LED,LOW);
        delay(100);
    }
}

void setup()
{
    Serial.begin(9600);

    pinMode(RELAY_LED,OUTPUT);
    pinMode(MOSFET_LED,OUTPUT);

    pinMode(FAN_IN1,OUTPUT);
    pinMode(FAN_IN2,OUTPUT);
    pinMode(FAN_IN3,OUTPUT);
    pinMode(FAN_IN4,OUTPUT);

    pinMode(STATUS_LED,OUTPUT);

    digitalWrite(RELAY_LED,LOW);
    digitalWrite(MOSFET_LED,LOW);

    digitalWrite(FAN_IN1,LOW);
    digitalWrite(FAN_IN2,LOW);
    digitalWrite(FAN_IN3,LOW);
    digitalWrite(FAN_IN4,LOW);

    Wire.begin();

    lcd.init();
    lcd.backlight();

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("ZIGBEE RX");
    lcd.setCursor(0,1);
    lcd.print("STARTING");

    blinkLED(3);

    delay(1500);

    lcd.clear();
}

void loop()
{
    while(Serial.available())
    {
        char c = Serial.read();

        if(c == '\n')
        {
            int p1 = rxData.indexOf("T:");
            int p2 = rxData.indexOf(",H:");
            int p3 = rxData.indexOf(",L:");
            int p4 = rxData.indexOf(",LED:");
            int p5 = rxData.indexOf(",MOTOR:");
            int p6 = rxData.indexOf(",LA:");
            int p7 = rxData.indexOf(",MA:");

            if(p1!=-1 && p2!=-1 && p3!=-1 && p4!=-1 && p5!=-1 && p6!=-1 && p7!=-1)
            {
                String sTemp  = rxData.substring(p1+2,p2);
                String sHum   = rxData.substring(p2+3,p3);
                String sLux   = rxData.substring(p3+3,p4);
                String sLed   = rxData.substring(p4+5,p5);
                String sMotor = rxData.substring(p5+7,p6);
                String sLA    = rxData.substring(p6+4,p7);
                String sMA    = rxData.substring(p7+4);

                temp = sTemp.toFloat();
                hum = sHum.toFloat();
                lux = sLux.toInt();


                led_cmd = sLed.toInt();
                motor_cmd = sMotor.toInt();

                led_auto = sLA.toInt();
                motor_auto = sMA.toInt();

                // Xóa cảnh báo khi MANUAL
                if(!motor_auto)
                {
                    tempWarning = false;
                    humWarning = false;
                }

                // Cảnh báo nhiệt độ chỉ khi quạt ở AUTO
                if(motor_auto && temp > 30 && !tempWarning)
                {
                    tempWarning = true;
                    warningTime = millis();
                }

                // Cảnh báo nhiệt độ cao
                if(motor_auto && temp > 30 && !tempWarning)
                {
                    tempWarning = true;
                    warningTime = millis();
                }

                // Cảnh báo độ ẩm cao
                if(motor_auto && hum > 80 && !humWarning)
                {
                    humWarning = true;
                    warningTime = millis();
                }
            }
            // Hiển thị LCD
            // Cảnh báo nhiệt độ
            if(tempWarning)
            {
                lcd.clear();

                // Dòng 1
                lcd.setCursor(0,0);
                lcd.print("NHIET DO CAO");

                // Dòng 2
                lcd.setCursor(0,1);
                lcd.print("T:");
                lcd.print(temp,1);
                lcd.print((char)223);   // ký hiệu độ
                lcd.print("C");

                if(millis() - warningTime > 3000)
                {
                    tempWarning = false;
                    lcd.clear();
                }
            }
            // canh bao do am
            else if(humWarning)
            {
                lcd.clear();

                // Dòng 1
                lcd.setCursor(0,0);
                lcd.print("DO AM CAO");

                // Dòng 2
                lcd.setCursor(0,1);
                lcd.print("H:");
                lcd.print(hum,0);
                lcd.print("%");

                if(millis() - warningTime > 3000)
                {
                    humWarning = false;
                    lcd.clear();
                }
            }

            // Hiển thị bình thường
            else
            {
                // Dòng 1
                lcd.setCursor(0,0);
                lcd.print("T:");
                lcd.print(temp,0);

                lcd.print(" H:");
                lcd.print(hum,0);

                lcd.print("    ");

                // Dòng 2
                lcd.setCursor(0,1);

                // Đèn
                if(led_auto)
                    lcd.print("D:A ");
                else
                    lcd.print("D:M ");

                if(digitalRead(RELAY_LED))
                    lcd.print("ON");
                else
                    lcd.print("OFF");

                lcd.print(" ");

                // Quạt
                if(motor_auto)
                    lcd.print("Q:A ");
                else
                    lcd.print("Q:M ");

                if(digitalRead(FAN_IN1))
                    lcd.print("ON");
                else
                    lcd.print("OFF");

                lcd.print("   ");
            }

            // Điều khiển đèn
            if(led_auto) // AUTO
            {
                if(lux < 300)
                {
                    digitalWrite(RELAY_LED,HIGH);
                    digitalWrite(MOSFET_LED,HIGH);
                }
                else
                {
                    digitalWrite(RELAY_LED,LOW);
                    digitalWrite(MOSFET_LED,LOW);
                }
            }
            else // MANUAL
            {
                digitalWrite(RELAY_LED,led_cmd);
                digitalWrite(MOSFET_LED,led_cmd);
            }

            // Điều khiển quạt
            if(motor_auto) // chế độ AUTO
            {
                if(temp > 30 || hum > 80)
                {
                    // bật quạt
                    digitalWrite(FAN_IN1,HIGH);
                    digitalWrite(FAN_IN2,LOW);
                }
                else
                {
                    // tắt quạt
                    digitalWrite(FAN_IN1,LOW);
                    digitalWrite(FAN_IN2,LOW);
                }
            }
            else  // chế độ MANUAL
            {
                if(motor_cmd)
                {
                    // bật quạt
                    digitalWrite(FAN_IN1,HIGH);
                    digitalWrite(FAN_IN2,LOW);
                }
                else
                {
                    // tắt quạt
                    digitalWrite(FAN_IN1,LOW);
                    digitalWrite(FAN_IN2,LOW);
                }
            }

            blinkLED(1);

            rxData = "";
        }
        else
        {
            rxData += c;
        }
    }
}
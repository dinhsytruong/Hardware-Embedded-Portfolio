#include <PS2X_lib.h>
#include <Servo.h>

PS2X ps2;
Servo gripper;

// PS2 (Theo sơ đồ mới của bạn)
#define PS2_DAT A2
#define PS2_CMD A3
#define PS2_CS  A4
#define PS2_CLK A5

// L298 (Dùng 4 chân PWM không bị Servo làm ảnh hưởng)
#define IN1 3
#define IN2 5
#define IN3 6
#define IN4 11

// STEP MOTOR
#define STEP_PIN 7
#define DIR_PIN 8

// LIMIT SWITCH
#define LIMIT_UP 4
#define LIMIT_DOWN 2

// SERVO (Chuyển sang chân 12)
#define SERVO_PIN 12

int openPos = 30;   // góc mở kẹp
int closePos = 60;  // góc kẹp

void stopMotor()
{
  analogWrite(IN1, 0);
  analogWrite(IN2, 0);
  analogWrite(IN3, 0);
  analogWrite(IN4, 0);
}

void stepUp()
{
  digitalWrite(DIR_PIN, HIGH);
  digitalWrite(STEP_PIN, HIGH);
  delayMicroseconds(200);
  digitalWrite(STEP_PIN, LOW);
  delayMicroseconds(200);
}

void stepDown()
{
  digitalWrite(DIR_PIN, LOW);
  digitalWrite(STEP_PIN, HIGH);
  delayMicroseconds(200);
  digitalWrite(STEP_PIN, LOW);
  delayMicroseconds(200);
}

void setup()
{
  Serial.begin(9600);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);

  pinMode(LIMIT_UP, INPUT_PULLUP);
  pinMode(LIMIT_DOWN, INPUT_PULLUP);

  gripper.attach(SERVO_PIN);
  gripper.write(openPos);

  ps2.config_gamepad(PS2_CLK, PS2_CMD, PS2_CS, PS2_DAT, false, false);
}

void loop()
{
  ps2.read_gamepad();

  // TIẾN
  if(ps2.Button(PSB_PAD_UP))
  {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }
  // LÙI
  else if(ps2.Button(PSB_PAD_DOWN))
  {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  }
  // RẼ TRÁI
  else if(ps2.Button(PSB_PAD_LEFT))
  {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }
  // RẼ PHẢI
  else if(ps2.Button(PSB_PAD_RIGHT))
  {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  }
  else
  {
    int turn = ps2.Analog(PSS_LX);    // cần trái -> trái phải
    int forward = ps2.Analog(PSS_RY); // cần phải -> tiến lùi

    int speedF = map(forward, 0, 255, 255, -255);
    int speedT = map(turn, 0, 255, -255, 255);

    int speedL = speedF + speedT;
    int speedR = speedF - speedT;

    speedL = constrain(speedL, -255, 255);
    speedR = constrain(speedR, -255, 255);

    // Motor trái
    if(speedL > 20)
    {
      analogWrite(IN1, 0);
      analogWrite(IN2, speedL);
    }
    else if(speedL < -20)
    {
      analogWrite(IN1, -speedL);
      analogWrite(IN2, 0);
    }
    else
    {
      analogWrite(IN1, 0);
      analogWrite(IN2, 0);
    }

    // Motor phải
    if(speedR > 20)
    {
      analogWrite(IN3, 0);
      analogWrite(IN4, speedR);
    }
    else if(speedR < -20)
    {
      analogWrite(IN3, -speedR);
      analogWrite(IN4, 0);
    }
    else
    {
      analogWrite(IN3, 0);
      analogWrite(IN4, 0);
    }
  }

  // ====== STEP ======
  if(ps2.Button(PSB_TRIANGLE))
  {
    if(digitalRead(LIMIT_UP) == HIGH)
    {
      stepUp();
    }
  }

  if(ps2.Button(PSB_CROSS))
  {
    if(digitalRead(LIMIT_DOWN) == HIGH)
    {
      stepDown();
    }
  }

  // ====== SERVO KẸP ======
  if(ps2.ButtonPressed(PSB_SQUARE))
  {
    gripper.write(closePos);
  }

  if(ps2.ButtonPressed(PSB_CIRCLE))
  {
    gripper.write(openPos);
  }

  delay(2);
}
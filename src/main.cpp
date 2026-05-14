#include <Wire.h>
#include <VL53L0X.h>

// ================= VL53L0X =================
VL53L0X loxLeft;
VL53L0X loxFront;
VL53L0X loxRight;

// ===== XSHUT =====
#define XSHUT_LEFT   4
#define XSHUT_FRONT  2
#define XSHUT_RIGHT  5

// ================= LINE SENSOR =================
#define S1 32
#define S2 33
#define S3 25
#define S4 26
#define S5 27

// ================= MOTOR =================
#define L1 14
#define L2 18

#define R1 13
#define R2 15

// ================= DISTANCE =================
int leftDistance;
int frontDistance;
int rightDistance;
// ===== FUNCTION =====
void readVL53();

void lineFollow();

void forward();

void turnLeft();

void turnRight();

void stopMotor();
// =================================================
// SETUP
// =================================================
void setup() {

  Serial.begin(115200);

  // ===== Line sensor =====
  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);
  pinMode(S5, INPUT);

  // ===== Motor =====
  pinMode(L1, OUTPUT);
  pinMode(L2, OUTPUT);

  pinMode(R1, OUTPUT);
  pinMode(R2, OUTPUT);

  // ===== XSHUT =====
  pinMode(XSHUT_LEFT, OUTPUT);
  pinMode(XSHUT_FRONT, OUTPUT);
  pinMode(XSHUT_RIGHT, OUTPUT);

  // Tắt hết sensor
  digitalWrite(XSHUT_LEFT, LOW);
  digitalWrite(XSHUT_FRONT, LOW);
  digitalWrite(XSHUT_RIGHT, LOW);

  delay(100);

  Wire.begin(21, 22);

  // ================= LEFT =================
  digitalWrite(XSHUT_LEFT, HIGH);
  delay(10);

  loxLeft.setTimeout(500);

  if (!loxLeft.init()) {
    Serial.println("LEFT FAIL");
    while (1);
  }

  loxLeft.setAddress(0x30);

  // ================= FRONT =================
  digitalWrite(XSHUT_FRONT, HIGH);
  delay(10);

  loxFront.setTimeout(500);

  if (!loxFront.init()) {
    Serial.println("FRONT FAIL");
    while (1);
  }

  loxFront.setAddress(0x31);

  // ================= RIGHT =================
  digitalWrite(XSHUT_RIGHT, HIGH);
  delay(10);

  loxRight.setTimeout(500);

  if (!loxRight.init()) {
    Serial.println("RIGHT FAIL");
    while (1);
  }

  loxRight.setAddress(0x32);

  // Start continuous mode
  loxLeft.startContinuous();
  loxFront.startContinuous();
  loxRight.startContinuous();

  Serial.println("READY");
}

// =================================================
// LOOP
// =================================================
void loop() {

  readVL53();

  Serial.print("L: ");
  Serial.print(leftDistance);

  Serial.print(" F: ");
  Serial.print(frontDistance);

  Serial.print(" R: ");
  Serial.println(rightDistance);

  // ================= OBSTACLE =================
  if (frontDistance < 150) {

    stopMotor();

    delay(200);

    // né vật
    if (leftDistance > rightDistance) {

      turnLeft();

      delay(400);

    } else {

      turnRight();

      delay(400);
    }

  } else {

    lineFollow();
  }

  delay(10);
}

// =================================================
// READ VL53
// =================================================
void readVL53() {

  leftDistance =
      loxLeft.readRangeContinuousMillimeters();

  frontDistance =
      loxFront.readRangeContinuousMillimeters();

  rightDistance =
      loxRight.readRangeContinuousMillimeters();
}

// =================================================
// LINE FOLLOW
// =================================================
void lineFollow() {

  int s1 = digitalRead(S1);
  int s2 = digitalRead(S2);
  int s3 = digitalRead(S3);
  int s4 = digitalRead(S4);
  int s5 = digitalRead(S5);

  // line đen = LOW

  // ===== đi thẳng =====
  if (
    (s2 == LOW && s3 == LOW && s4 == LOW) ||
    (s3 == LOW)
  ) {

    forward();
  }

  // ===== lệch trái =====
  else if (
    s1 == LOW ||
    s2 == LOW
  ) {

    turnLeft();
  }

  // ===== lệch phải =====
  else if (
    s4 == LOW ||
    s5 == LOW
  ) {

    turnRight();
  }

  else {

    stopMotor();
  }
}

// =================================================
// MOTOR
// =================================================
void forward() {

  digitalWrite(L1, HIGH);
  digitalWrite(L2, LOW);

  digitalWrite(R1, HIGH);
  digitalWrite(R2, LOW);
}

void turnLeft() {

  digitalWrite(L1, LOW);
  digitalWrite(L2, LOW);

  digitalWrite(R1, HIGH);
  digitalWrite(R2, LOW);
}

void turnRight() {

  digitalWrite(L1, HIGH);
  digitalWrite(L2, LOW);

  digitalWrite(R1, LOW);
  digitalWrite(R2, LOW);
}

void stopMotor() {

  digitalWrite(L1, LOW);
  digitalWrite(L2, LOW);

  digitalWrite(R1, LOW);
  digitalWrite(R2, LOW);
}
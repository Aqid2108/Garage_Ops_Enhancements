/*
  PetRobot v2.1 - 4x DC motor (2x TB6612FNG) + quadrature encoders, bring-up sketch

  Pin map read from PetRobot_v2.1/PetRobot.kicad_pcb (nets on U1, U5, U6, J3-J6).
  Board : ESP32-S3-DevKitC-1 (N8R8), Arduino-ESP32 core 2.x or 3.x
  Tools : USB CDC On Boot = Enabled (the board is programmed over native USB)

  Put the robot on a stand before running: the self-test spins every motor.
*/
#include <Arduino.h>
#include "driver/gpio.h"

// ---------------- Pin map ----------------
struct MotorPins { uint8_t in1, in2, pwm, encA, encB; };

static const MotorPins M[4] = {
  //  IN1 IN2 PWM  ENC_A ENC_B
  {    4,  5,  6,    1,    2 },   // M1  J3  U5 channel A  (AIN1, AIN2, PWMA)
  {    7,  8,  9,   18,   21 },   // M2  J4  U5 channel B  (BIN1, BIN2, PWMB)
  {   10, 11, 12,   15,   16 },   // M3  J5  U6 channel A
  {   13, 14, 17,   38,   39 },   // M4  J6  U6 channel B
};
static const uint8_t PIN_STBY = 48;   // MOTOR_STBY, shared by both TB6612 (HIGH = enabled)

// ---------------- Settings ----------------
static const uint32_t PWM_FREQ = 20000;            // Hz, inaudible; TB6612 allows up to 100 kHz
static const uint8_t  PWM_BITS = 10;               // duty 0..1023
static const int      PWM_MAX  = (1 << PWM_BITS) - 1;

// Flip these if a motor turns the wrong way / counts go negative when driven "forward".
static const bool INVERT_MOTOR[4] = { false, false, false, false };
static const bool INVERT_ENC[4]   = { false, false, false, false };

// PLACEHOLDER: counts per OUTPUT-shaft revolution at x4 decoding
// = encoder PPR x 4 x gearbox ratio. Set it from your motor's datasheet.
static const float ENC_CPR = 2464.0f;

// ---------------- PWM (works on core 2.x and 3.x) ----------------
static void pwmAttach(uint8_t m) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(M[m].pwm, PWM_FREQ, PWM_BITS);
#else
  ledcSetup(m, PWM_FREQ, PWM_BITS);
  ledcAttachPin(M[m].pwm, m);
#endif
}
static void pwmWrite(uint8_t m, uint32_t duty) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(M[m].pwm, duty);
#else
  ledcWrite(m, duty);
#endif
}

// ---------------- Motors ----------------
void motorsBegin() {
  pinMode(PIN_STBY, OUTPUT);
  digitalWrite(PIN_STBY, LOW);                     // drivers asleep while pins are set up
  for (uint8_t m = 0; m < 4; m++) {
    pinMode(M[m].in1, OUTPUT);
    pinMode(M[m].in2, OUTPUT);
    digitalWrite(M[m].in1, LOW);
    digitalWrite(M[m].in2, LOW);
    pwmAttach(m);
    pwmWrite(m, 0);
  }
  digitalWrite(PIN_STBY, HIGH);
}

// speed: -1023..1023 (sign = direction, 0 = coast)
void motorSet(uint8_t m, int speed) {
  speed = constrain(speed, -PWM_MAX, PWM_MAX);
  if (INVERT_MOTOR[m]) speed = -speed;
  if (speed > 0)      { digitalWrite(M[m].in1, HIGH); digitalWrite(M[m].in2, LOW);  }
  else if (speed < 0) { digitalWrite(M[m].in1, LOW);  digitalWrite(M[m].in2, HIGH); }
  else                { digitalWrite(M[m].in1, LOW);  digitalWrite(M[m].in2, LOW);  }  // coast
  pwmWrite(m, (uint32_t)abs(speed));
}

// Short brake: both inputs HIGH.
void motorBrake(uint8_t m) {
  digitalWrite(M[m].in1, HIGH);
  digitalWrite(M[m].in2, HIGH);
  pwmWrite(m, 0);
}

// ---------------- Encoders (x4 quadrature, interrupt on both edges of A and B) ----------------
static volatile int32_t encCount[4];
static volatile uint8_t encPrev[4];
static uint8_t encPinA[4], encPinB[4];             // copied to RAM so the ISR never touches flash
DRAM_ATTR static const int8_t QDEC[16] = {
   0, +1, -1,  0,
  -1,  0,  0, +1,
  +1,  0,  0, -1,
   0, -1, +1,  0
};

static void IRAM_ATTR encISR(void *arg) {
  uint8_t m = (uint8_t)(uintptr_t)arg;
  uint8_t s = (gpio_get_level((gpio_num_t)encPinA[m]) << 1) | gpio_get_level((gpio_num_t)encPinB[m]);
  encCount[m] = encCount[m] + QDEC[(encPrev[m] << 2) | s];
  encPrev[m] = s;
}

void encodersBegin() {
  for (uint8_t m = 0; m < 4; m++) {
    encPinA[m] = M[m].encA;
    encPinB[m] = M[m].encB;
    pinMode(encPinA[m], INPUT_PULLUP);             // encoders are powered from 3V3 on J3-J6
    pinMode(encPinB[m], INPUT_PULLUP);
    encCount[m] = 0;
    encPrev[m] = (digitalRead(encPinA[m]) << 1) | digitalRead(encPinB[m]);
    attachInterruptArg(encPinA[m], encISR, (void *)(uintptr_t)m, CHANGE);
    attachInterruptArg(encPinB[m], encISR, (void *)(uintptr_t)m, CHANGE);
  }
}

int32_t encoderCount(uint8_t m) {
  int32_t c = encCount[m];
  return INVERT_ENC[m] ? -c : c;
}

// ---------------- Bring-up ----------------
static void testMotor(uint8_t m) {
  for (int dir = 1; dir >= -1; dir -= 2) {
    int32_t c0 = encoderCount(m);
    motorSet(m, dir * 600);
    delay(1000);
    motorSet(m, 0);
    delay(400);
    int32_t d = encoderCount(m) - c0;
    const char *verdict = (d == 0)                 ? "NO PULSES - check encoder wiring / 3V3"
                        : ((d > 0) == (dir > 0))   ? "ok"
                                                   : "SIGN WRONG - flip INVERT_ENC (or INVERT_MOTOR)";
    Serial.printf("M%u %s: %ld counts (%.2f rev)  %s\n",
                  m + 1, dir > 0 ? "fwd" : "rev", (long)d, d / ENC_CPR, verdict);
  }
}

void setup() {
  Serial.begin(115200);
  uint32_t t0 = millis();
  while (!Serial && millis() - t0 < 3000) delay(10);

  motorsBegin();
  encodersBegin();

  Serial.println("Self-test starts in 3 s - robot on a stand!");
  delay(3000);
  for (uint8_t m = 0; m < 4; m++) testMotor(m);
  Serial.println("Self-test done. Live encoder view (turn wheels by hand):");
}

void loop() {
  static int32_t last[4];
  static uint32_t lastMs = millis();
  delay(200);
  uint32_t now = millis();
  float dt = (now - lastMs) / 1000.0f;
  lastMs = now;
  for (uint8_t m = 0; m < 4; m++) {
    int32_t c = encoderCount(m);
    float rpm = (c - last[m]) / dt / ENC_CPR * 60.0f;
    last[m] = c;
    Serial.printf("M%u %8ld (%6.1f rpm)   ", m + 1, (long)c, rpm);
  }
  Serial.println();
}

// =====================================================================
// IoT 4WD Robot Car (NodeMCU ESP8266 + Blynk)
// ---------------------------------------------------------------------
// Board:        NodeMCU ESP8266
// Motor driver: L298N (remove the ENA / ENB jumpers on the module)
// Control:      Blynk app over Wi-Fi (Serial monitor at 9600 baud)
//
// Pin map (NodeMCU -> L298N), matches the carrier PCB in /pcb:
//   ENA  D1  -> ENA  (PWM speed, left motors)
//   IN1  D0  -> IN1
//   IN2  D2  -> IN2
//   IN3  D5  -> IN3
//   IN4  D6  -> IN4
//   ENB  D7  -> ENB  (PWM speed, right motors)
//
// Blynk virtual pins:
//   V1  button  right motors forward   (IN3 / IN4)
//   V2  button  right motors backward  (IN3 / IN4)
//   V3  button  left motors forward    (IN1 / IN2)
//   V4  button  left motors backward   (IN1 / IN2)
//   V5  slider  speed 0-100 %          (ENA and ENB)
//
// Before uploading: set YOUR_AUTH_TOKEN, YOUR_WIFI_SSID and
// YOUR_WIFI_PASSWORD below.
//
// Author: Technolokar (Ajay Arjun Mannolkar)
// =====================================================================

#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char auth[] = "YOUR_AUTH_TOKEN";    // from the Blynk template of the project
char ssid[] = "YOUR_WIFI_SSID";     // Wi-Fi / hotspot name
char pass[] = "YOUR_WIFI_PASSWORD"; // Wi-Fi / hotspot password

// L298N pins (all boot-safe; ENA and ENB support PWM)
#define ENA D1  // speed, left motors
#define IN1 D0  // left motors direction
#define IN2 D2
#define IN3 D5  // right motors direction
#define IN4 D6
#define ENB D7  // speed, right motors

const int PWM_MAX = 1023;  // analogWrite range used below
int speedPercent = 100;    // set from the V5 slider

// Apply the current speed to both enable pins
void applySpeed() {
  int duty = map(speedPercent, 0, 100, 0, PWM_MAX);
  analogWrite(ENA, duty);
  analogWrite(ENB, duty);
}

// dir: 1 = forward, -1 = backward, 0 = stop
void setRightMotors(int dir) {
  digitalWrite(IN3, dir == 1 ? HIGH : LOW);
  digitalWrite(IN4, dir == -1 ? HIGH : LOW);
}

void setLeftMotors(int dir) {
  digitalWrite(IN1, dir == -1 ? HIGH : LOW);
  digitalWrite(IN2, dir == 1 ? HIGH : LOW);
}

// SETUP
void setup()
{
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Motors stopped at power-on
  setLeftMotors(0);
  setRightMotors(0);

  analogWriteRange(PWM_MAX);  // same range on every ESP8266 core version
  analogWriteFreq(1000);      // 1 kHz PWM for the motors
  applySpeed();

  Serial.begin(9600);
  Blynk.begin(auth, ssid, pass);
}

// Sync the slider value after (re)connecting to Blynk
BLYNK_CONNECTED() {
  Blynk.syncVirtual(V5);
}

// RIGHT MOTORS FORWARD
BLYNK_WRITE(V1) {
  int button = param.asInt();
  Serial.println(button ? "Right forward" : "Right stop");
  setRightMotors(button ? 1 : 0);
}

// RIGHT MOTORS BACKWARD
BLYNK_WRITE(V2) {
  int button = param.asInt();
  Serial.println(button ? "Right backward" : "Right stop");
  setRightMotors(button ? -1 : 0);
}

// LEFT MOTORS FORWARD
BLYNK_WRITE(V3) {
  int button = param.asInt();
  Serial.println(button ? "Left forward" : "Left stop");
  setLeftMotors(button ? 1 : 0);
}

// LEFT MOTORS BACKWARD
BLYNK_WRITE(V4) {
  int button = param.asInt();
  Serial.println(button ? "Left backward" : "Left stop");
  setLeftMotors(button ? -1 : 0);
}

// SPEED SLIDER (0-100 %)
BLYNK_WRITE(V5) {
  speedPercent = constrain(param.asInt(), 0, 100);
  Serial.print("Speed: ");
  Serial.print(speedPercent);
  Serial.println(" %");
  applySpeed();
}

// MAIN LOOP
void loop()
{
  Blynk.run(); // keep the Blynk connection alive and handle button events
}

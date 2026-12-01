/*
 * Low-Cost Pulse Oximeter — firmware
 * Board:   Arduino Nano 33 IoT
 * Sensor:  SparkFun Pulse Oximeter & Heart Rate Sensor (MAX30101 + MAX32664 biometric hub), I2C
 * Display: 2-digit multiplexed 7-segment display
 *
 * - Reads SpO2 and heart rate from the sensor hub
 * - Push button toggles the display between heart rate (LED off) and SpO2 (LED on)
 * - Streams "SpO2,HR" CSV lines over serial (115200 baud) for live plotting in MATLAB,
 *   only when the sensor reports confidence > 90 %
 *
 * Requires: "SparkFun Bio Sensor Hub Library" (Arduino Library Manager)
 * DAPP1 Design Challenge, Imperial College London, June 2025
 */

//include library
#include <Wire.h>
#include <SparkFun_Bio_Sensor_Hub_Library.h>

// Pin Configuration 
const int segmentPins[] = {2, 3, 4, 5, 6, 7, 8}; // Shared a to g
const int digitPins[] = {13, 10}; // Digit control pins: DP1 (tens), DP2 (ones)
const int mfioPin = 14;
const int ButtonPin = A1;
const int LEDPin = 11;
const int sensorResetPin = A6;

// Segment Map (0–9, blank) 
const byte segmentMap[11][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}, // 9
  {0,0,0,0,0,0,0}  // blank
};

// Sensor Setup 
SparkFun_Bio_Sensor_Hub healthSensor(sensorResetPin, mfioPin);
bioData sensorData;

//  Display State 
bool showSpO2 = false;
bool lastButtonState = HIGH;

//  Setup 
void setup() {
  Serial.begin(115200);
  Serial.println("Setup started");
  delay(2000);  // Give time for sensor to start up
  Wire.begin();
// 7-segment setup 
  for (int i = 0; i < 7; i++) {
    pinMode(segmentPins[i], OUTPUT);
  }
//digital pin setup
  for (int i = 0; i < 2; i++) {
    pinMode(digitPins[i], OUTPUT);
    digitalWrite(digitPins[i], HIGH); // Initial status
  }
  pinMode(ButtonPin, INPUT_PULLUP);
  pinMode(sensorResetPin, OUTPUT);
  pinMode(LEDPin,OUTPUT);

  if (healthSensor.begin() == 0) {
    Serial.println("Sensor started!");
  }
  else{
    Serial.println("Sensor not Found!");

  }

  if (healthSensor.configBpm(MODE_ONE) == 0) {
    Serial.println("Sensor configured");
  }
  else{
    Serial.println("Sensor config FAIL!");
  }
  Serial.println("Loading up the buffer with data....");
  delay(2000);

}

// Display a digit on 7-segment 
void displayDigit(int digitIndex, int value) {
  digitalWrite(digitPins[digitIndex], LOW); // Enable current digit
  for (int i = 0; i < 7; i++) {
    digitalWrite(segmentPins[i], segmentMap[value][i]);
  }
  delay(5);
  digitalWrite(digitPins[digitIndex], HIGH); // Disable after brief show
}

void loop() {
  //Debouncing the button
  bool currentButton = digitalRead(ButtonPin);
  if (currentButton == LOW && lastButtonState == HIGH) {
    showSpO2 = !showSpO2;
    Serial.println("Button Pressed. Changing Display Mode");
    delay(200);
  }
  lastButtonState = currentButton;
//Controlling LED(LED on:Oxygen LED off:Heart Rate)
//read sensor and button status to prepare output
  sensorData = healthSensor.readBpm();
  int displayValue;
  if (showSpO2){
    displayValue = sensorData.oxygen;
    digitalWrite(LEDPin,HIGH);
   }
  else{
    displayValue = sensorData.heartRate;
    digitalWrite(LEDPin,LOW);
  }
  displayValue = constrain(displayValue, 0, 99);
  //displayValue = 88;  Fixed test value to debug in case 7-segment doesn't work ( 88 is used since it lights up all segments)
  // Serial monitor Output
  // Only print when values are valid
  if (sensorData.confidence > 90 && sensorData.oxygen > 0 && sensorData.heartRate > 0) {
  Serial.print(sensorData.oxygen);
  Serial.print(",");
  Serial.println(sensorData.heartRate);
  }

//delay
for (int time = 0; time < 200; time++){
//Separate digit display
    int tens = displayValue / 10;
    int ones = displayValue % 10;

    displayDigit(0, tens);  // DP1 (tens)
    displayDigit(1, ones);  // DP2 (ones)
}
}
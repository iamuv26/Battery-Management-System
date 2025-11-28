#include <Arduino.h>
#line 1 "C:\\Users\\Sooraj\\Desktop\\Battery Management System\\Proteus\\FinalCode\\FinalCode.ino"
//This Code is Written by Yuvraj Singh Yadav
//Electrical Engineering HBTU


#include <OneWire.h>
#include <DFRobot_LCD.h>
//#include <Wire.h>
//#include <Preferences.h>
 #include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>

  const int colorR = 255;
  const int colorG = 0;
  const int colorB = 0;
#define ONE_WIRE_BUS 8
OneWire oneWire(ONE_WIRE_BUS);
DFRobot_LCD lcd(16,2);
DallasTemperature sensors(&oneWire);
float temperatureC;

#define ANALOG_IN_PIN A0
float adc_voltage = 0.0;
float in_voltage = 0.0;
float R1 = 30000.0;
float R2 = 7500.0;
float ref_voltage = 5;
int adc_value = 0;

#define ANALOG_IN A1
float adc_voltage_A = 0.0;
float in_voltage_B = 0.0;
float R12 = 30000.0;
float R22 = 7500.0;
float ref_voltage_C = 5;
int adc_value_D = 0;

const int sensorIn = A2;
int mVperAmp = 185;
int Watt = 0;
double Voltage = 0;
double VRMS = 0;
double AmpsRMS = 0;

int motorrelay = 10;
int solarrelay = 9;
int acrelay = 2;


int Shourt_Pin = 3;
int Shourt_circit;

int Set_voltage_Pin = 4;
int Up_Pin = 5;
int Down_Pin = 6;
int Set_voltage, Up, Down;

float Counter0, Counter1, Counter2;

float chargingStartVoltage;
float chargingStopVoltage;

//Preferences preferences;

#line 65 "C:\\Users\\Sooraj\\Desktop\\Battery Management System\\Proteus\\FinalCode\\FinalCode.ino"
void setup();
#line 97 "C:\\Users\\Sooraj\\Desktop\\Battery Management System\\Proteus\\FinalCode\\FinalCode.ino"
void loop();
#line 248 "C:\\Users\\Sooraj\\Desktop\\Battery Management System\\Proteus\\FinalCode\\FinalCode.ino"
float getVPP();
#line 65 "C:\\Users\\Sooraj\\Desktop\\Battery Management System\\Proteus\\FinalCode\\FinalCode.ino"
void setup() {
  sensors.begin();
  Serial.begin(9600);

    lcd.init();
    lcd.setRGB(colorR, colorG,colorB);//If the module is a monochrome screen, you need to shield it
    lcd.print("Welcome");
    delay(500);
    lcd.clear();
 

  pinMode(ANALOG_IN_PIN, INPUT);
  pinMode(ANALOG_IN, INPUT);
  pinMode(Shourt_Pin, INPUT);
  pinMode(sensorIn, INPUT);

  pinMode(Set_voltage_Pin, INPUT);
  pinMode(Up_Pin, INPUT);
  pinMode(Down_Pin, INPUT);

  pinMode(solarrelay, OUTPUT);
  pinMode(motorrelay, OUTPUT);
  pinMode(acrelay, OUTPUT);
}
  // Load voltage values from Preferences
  //preferences.begin("charging", false);
  //chargingStartVoltage = preferences.getFloat("startVoltage", 0.0);
  //chargingStopVoltage = preferences.getFloat("stopVoltage", 0.0);
  //preferences.end();

  // Serial.println("Loaded from Preferences - Start Voltage: " + String(chargingStartVoltage) + ", Stop Voltage: " + String(chargingStopVoltage));
 
void loop(){
  adc_value = analogRead(ANALOG_IN_PIN);
  adc_voltage = (adc_value * ref_voltage) / 1024.0;
  //4095 is equal to 3.3v
  in_voltage = adc_voltage / (R2 / (R1 + R2));
  Serial.print("\t Voltage battery = ");
  Serial.print(in_voltage, 2);

  adc_value_D = analogRead(ANALOG_IN);
 adc_voltage_A = (adc_value_D * ref_voltage_C) / 1024.0;
  in_voltage_B = adc_voltage_A / (R22 / (R12 + R22));
  Serial.print("\t Voltage Solar = ");
  Serial.print(in_voltage_B, 2);

  Voltage = getVPP();
  VRMS = (Voltage / 2.0) * 0.707;
  AmpsRMS = (VRMS * 1000) / mVperAmp;

  Serial.print("\t ");
  Serial.print(AmpsRMS);
  Serial.print(" Amps RMS -- ");
  Watt = (AmpsRMS * 12.7);
  Serial.print(Watt);
  Serial.print(" Watts");

  sensors.requestTemperatures();
 delay(1000);
  temperatureC = sensors.getTempCByIndex(0);
  delay(1000);
  if (temperatureC >-127) {
    Serial.print("\t Temperature: ");
    Serial.print(temperatureC);
    Serial.print(" C");
  } else {
    Serial.println("Error: Could not read temperature data");
  delay(1000);
  }

  Shourt_circit = digitalRead(Shourt_Pin);
  Serial.print("\t Shourt_circit");
  Serial.print(Shourt_circit);

  Set_voltage = digitalRead(Set_voltage_Pin);
  Serial.print("\t Set_voltage");
  Serial.print(Set_voltage);

  Up = digitalRead(Up_Pin);
  Serial.print("\t Up");
  Serial.print(Up);

  Down = digitalRead(Down_Pin);
  Serial.print("\t Down");
  Serial.print(Down);

  if (Set_voltage == 1) {
    delay(300);
    Counter0 = Counter0 + 1;
    if (Counter0 >= 3) {
      Counter0 = 0;
    }
  }
  Serial.print("\t Counter0: ");
  Serial.print(Counter0);

  if (Up == 1) {
    delay(300);
    Counter1 = Counter1 + 1.0;
    if (Counter1 >= 15.0) {
      Counter1 = 0;
    }
  }
  if (Down == 1) {
    delay(300);
    Counter1 = Counter1 - 1.0;
    if (Counter1 <= 0.0) {
      Counter1 = 0;
    }
  }
  Serial.print("\t Counter1: ");
  Serial.print(Counter1);

  if (Counter0 == 0) {
    lcd.setCursor(0, 0);
    lcd.print("Voltage = ");
    lcd.setCursor(10, 0);
    lcd.print(in_voltage, 2);
    delay(400);
    lcd.clear();
  } else if (Counter0 == 1) {
    lcd.setCursor(0, 0);
    lcd.print("Start Charging");
    lcd.setCursor(0, 1);
    lcd.print("Voltage:");
    lcd.print(Counter1, 2);
    delay(400);
    lcd.clear();
    chargingStartVoltage = Counter1;
  } else if (Counter0 == 2) {
    lcd.setCursor(0, 0);
    lcd.print("Stop Charging");
    lcd.setCursor(0, 1);
    lcd.print("Voltage:");
    lcd.print(Counter1, 2);
    delay(400);
    lcd.clear();
    chargingStopVoltage = Counter1;
  }
//correction
  // Save voltage values to Preferences
 // preferences.begin("charging", false);
  // preferences.putFloat("startVoltage", chargingStartVoltage);
   //preferences.putFloat("stopVoltage", chargingStopVoltage);
  // preferences.end();

  //Serial.println("Stored in Preferences - Start Voltage: " + String(chargingStartVoltage) + ", Stop Voltage: " + String(chargingStopVoltage));

  if (in_voltage < chargingStartVoltage) {
    Serial.print("\t Charging Start");
    if (in_voltage_B >= 10) {
      digitalWrite(solarrelay, HIGH);
      digitalWrite(acrelay, LOW);
      Serial.print("\t Solar Charging");
    } else if (in_voltage_B <= 10) {
      digitalWrite(solarrelay, LOW);
      digitalWrite(acrelay, HIGH);
      Serial.print("\t AC Charging");
    }
  } else if (in_voltage > chargingStopVoltage) {
    digitalWrite(solarrelay, LOW);
    digitalWrite(acrelay, LOW);
    Serial.print("\t Charging stopped");
  }

  Serial.print("\t Start: ");
  Serial.print(chargingStartVoltage);

  Serial.print("\t Stop: ");
  Serial.print(chargingStopVoltage);

  // Condition
  if ((in_voltage <= 10) || (in_voltage >= 14) || (temperatureC >= 40) || (AmpsRMS >= 4)) {
    delay(500);
    digitalWrite(motorrelay, LOW);
    Serial.println(" \t  Relay OFF");
  } else {
    digitalWrite(motorrelay, HIGH);
    Serial.println(" \t  Relay ON");
  }
  Serial.println();
}

float getVPP() {
  float result;
  int readValue;
  int maxValue = 0;
  int minValue = 1024;

  uint32_t start_time = millis();
  while ((millis() - start_time) < 1000)
   {
    readValue = analogRead(sensorIn);
     //delay(500);
    if (readValue > maxValue) {
      maxValue = readValue;
    }
    if (readValue < minValue) {
      minValue = readValue;
    }
  }

  result = ((maxValue - minValue) * 5.0) / 1024.0;
  return result;
}

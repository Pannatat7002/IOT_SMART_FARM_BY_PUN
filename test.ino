#define BLYNK_TEMPLATE_ID "TMPL6NwQJmbdq"
#define BLYNK_TEMPLATE_NAME "Garden"
#define BLYNK_AUTH_TOKEN "iFPz-RhnYbf71qg105AgUKXHWabiJdEh"
#define BLYNK_PRINT Serial

#define S0_PIN 18
#define S1_PIN 19
#define S2_PIN 5
#define Z_PIN 34
int analog1, analog2, analog3, analog4, analog5, analog6;
float volt1, volt2, volt3, volt4, volt5, volt6;
float sum, avg;


#include <WiFi.h>
#include <WiFiManager.h>
#include <BlynkSimpleEsp32.h>
#include<DNSServer.h> 
#include<WiFiManager.h> 
//#include <ESP8266WiFi.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <BH1750FVI.h>
#include "RTClib.h"
#include <TimeLib.h>
RTC_DS1307 rtc;
char daysOfTheWeek[7][12] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};

int ResetWifi = 16; //กำหนดขารีเซ็ทำไวไฟที่ขา D0
BH1750FVI LightSensor(BH1750FVI::k_DevModeContLowRes);

char auth[] = "iFPz-RhnYbf71qg105AgUKXHWabiJdEh"; //Auth Token ที่ได้จากเมลล์
int notifyHours[] = {6, 8, 10, 12, 14, 16, 18, 20};
//int h = now.hour();
int wateringHours[] = {18, 20, 22, 24, 2, 4, 6, 8,};
//int sensorPin = 34;

#define RELAY_FORWARD 26
#define RELAY_BACKWARD 27
#define LIMIT_FORWARD 32
#define LIMIT_BACKWARD 33
#define relaywt 25
bool forward_done = false;
bool backward_done = false;
bool watering = false;   // สถานะการรดน้ำ
int a =0;
// เพิ่มตัวแปรสถานะ
bool isOpening = false;
bool isClosing = false;

unsigned long lastLightCheck = 0;
unsigned long lastSoilCheck = 0;
const unsigned long checkInterval = 15UL * 1000UL;//10UL * 60UL * 1000UL; // 10 นาที
const unsigned long motorRunTime = 5UL * 1000UL;//180000; // 3 นาที
bool isOpening = false;
bool isClosing = false;
unsigned long motorStartTime = 0;

int lux;               // สำหรับค่าแสง
int sensorValue;       // สำหรับค่าเซ็นเซอร์ดิน
int soilPercent;       // ค่าความชื้นดิน
int m, s;              // นาที, วินาที ถ้าจำเป็น

WidgetLED led1(V0);

void setup() {
    Serial.begin (115200);
    LightSensor.begin(); 
    pinMode (ResetWifi, INPUT_PULLUP); 
    pinMode(RELAY_FORWARD, OUTPUT);
    pinMode(RELAY_BACKWARD, OUTPUT);
    pinMode(LIMIT_FORWARD, INPUT_PULLUP);
    pinMode(LIMIT_BACKWARD, INPUT_PULLUP);
    pinMode(relaywt, OUTPUT);
    pinMode(S0_PIN, OUTPUT);
    pinMode(S1_PIN, OUTPUT);
    pinMode(S2_PIN, OUTPUT);
    digitalWrite(RELAY_FORWARD, LOW);   // ปิดรีเลย์
    digitalWrite(RELAY_BACKWARD, LOW);  // ปิดรีเลย์
    WiFiManager wifiManager; 
    for (int i = 5; i>0; i--) { 
        delay(1000);
      }
    wifiManager.setTimeout(60);
    if(digitalRead (ResetWifi) == LOW){
        Serial.println("Reset Wifi"); 
        wifiManager.resetSettings();
      }
        wifiManager.autoConnect ("Esp32"); //ตั้งชื่อไวไฟ
    
    Blynk.config(auth); //เป็นจาก WiFi.begin เป็น Blynk.config
    Blynk.connect();

    #ifndef ESP32
  while (!Serial); // wait for serial port to connect. Needed for native USB
#endif

  if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    Serial.flush();
    while (1) delay(10);
  }

  if (! rtc.isrunning()) {
    Serial.println("RTC is NOT running, let's set the time!");
    // When time needs to be set on a new device, or after a power loss, the
    // following line sets the RTC to the date & time this sketch was compiled
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    // This line sets the RTC with an explicit date & time, for example to set
    // January 21, 2014 at 3am you would call:
   //  rtc.adjust(DateTime(2025, 3, 17, 21, 2, 0));
  }
}
/*BLYNK_WRITE(V1)
{
  if (param.asInt() == 1) {
      led1.on();
      Blynk.logEvent("garden_esp8266");
  }
  if (param.asInt() == 0) {
      led1.off();
  }
}*/
BLYNK_WRITE(V0)
{
  if (param.asInt() == 1) {
  a=1;

}
  if (param.asInt() == 0) {
    a=0;
  }
}



void loop(){
  Blynk.run();
  uint16_t lux = 0;        // ประกาศไว้ที่นี่ให้ใช้ได้ทั้ง loop
  int sensorValue = 0;
  if (a == 1) {
   DateTime now = rtc.now();
  if (millis() - lastLightCheck >= checkInterval) {
    lastLightCheck = millis();
  }
  int h,m,s;  
  lux = LightSensor.GetLightIntensity();
  lux = map(lux, 0, 65535, 0, 100);
  //----------------------------------------------

  if (millis() - lastSoilCheck >= checkInterval) {
    lastSoilCheck = millis();

  analog1 = analog_Read(0);
  volt1 = ((analog1 * 5.0) / 1023.0) /2 * 10;
  //Serial.print("Y0="); Serial.println(volt1);

  analog2 = analog_Read(1);
  volt2 = ((analog2 * 5.0) / 1023.0) /2 * 10;
  //Serial.print("Y1="); Serial.println(volt2);

  analog3 = analog_Read(2);
  volt3 = ((analog3 * 5.0) / 1023.0) /2 * 10;
  //Serial.print("Y2="); Serial.println(volt3);

  analog4 = analog_Read(3);
  volt4 = ((analog4 * 5.0) / 1023.0) /2 * 10;
  //Serial.print("Y3="); Serial.println(volt4);

  analog5 = analog_Read(4);
  volt5 = ((analog5 * 5.0) / 1023.0) / 2 * 10;
  //Serial.print("Y4="); Serial.println(volt5);

  analog6 = analog_Read(5);
  volt6 = ((analog6 * 5.0) / 1023.0) / 2 * 10;
  //Serial.print("Y5="); Serial.println(volt6);

  //sum = volt1 + volt2;
  //avg = sum / 2.0;
  //float minVolt = 2.0; // ดินแห้ง
  //float maxVolt = 4.5; // ดินชื้นเต็ม
  //float sensorValue = (avg - minVolt) / (maxVolt - minVolt) * 100.0;
  sensorValue = constrain(sensorValue, 0, 100);
  sum = volt1 + volt2 + volt3 + volt4 + volt5 + volt6;
  avg = sum / 6.0;
  //Serial.print("avg="); Serial.println(avg);
sensorValue = map(avg, 100, 40, 0, 100);
//Serial.print("avg0="); Serial.println(sensorValue);
//------------------------------------------------------------
  //sensorValue = analogRead(sensorPin);
  //sensorValue = map(sensorValue, 400, 1024, 100, 0);
  Serial.print("Soil moisture: ");
  Serial.print(sensorValue);
  Serial.println(" %");
  Serial.print("Light: ");
  Serial.println(lux);
   Serial.print(now.year(), DEC);
    Serial.print('/');
    Serial.print(now.month(), DEC);
    Serial.print('/');
    Serial.print(now.day(), DEC);
    Serial.print(" (");
    Serial.print(daysOfTheWeek[now.dayOfTheWeek()]);
    Serial.print(") ");
    Serial.print(now.hour(), DEC);
    Serial.print(':');
    Serial.print(now.minute(), DEC);
    Serial.print(':');
    Serial.print(now.second(), DEC);
    Serial.println();
  Blynk.virtualWrite(V2, sensorValue);
  Blynk.virtualWrite(V4, lux);
  h = now.hour();
  m =now.minute();
  s =now.second();

  
//for (int i = 0; i < sizeof(notifyHours)/sizeof(notifyHours[0]); i++) {
  //if (h == notifyHours[i] && m == 0 && s == 0) {
    //Blynk.logEvent("garden_esp8266", String("Humidity now (%): ") + sensorValue);
  //}
//}

for (int i = 0; i < sizeof(wateringHours)/sizeof(wateringHours[0]); i++) {
  if (h == notifyHours[i] && m == 0 && s == 0) {
    Blynk.logEvent("garden_esp8266", String("Humidity now (%): ") + sensorValue);
  }
}

  // ตรวจเวลา
  if ((h >= 18 && h <= 23) || (h >= 0 && h < 8)) {
    // ช่วงเวลารดน้ำ (18:00 - 08:00)
    
    if (sensorValue <= 140 ) {
      watering = true;   // เริ่มรดน้ำ
    } 
    else if (sensorValue >= 144) {
      watering = false;  // หยุดรดน้ำ
    }

    // ควบคุมรีเลย์ตามสถานะ
    if (watering) {
      digitalWrite(relaywt, HIGH);
      Blynk.virtualWrite(V3, HIGH);
      Serial.println("กำลังรดน้ำ...");
    } else {
      digitalWrite(relaywt, LOW);
      Blynk.virtualWrite(V3, LOW);
      Serial.println("หยุดรดน้ำแล้ว");
    }

  } else {
    // นอกช่วงเวลา -> หยุดรดน้ำ
    watering = false;
    digitalWrite(relaywt, LOW);
    Blynk.virtualWrite(V3, LOW);
  }


    
  //if(sensorValue < 40 ){
    //digitalWrite(relaywt,HIGH);
    //Blynk.virtualWrite(V3, HIGH);
  //}else{
    //digitalWrite(relaywt,LOW);
    //Blynk.virtualWrite(V3, LOW);
  //}
  
// ตรรกะใหม่สำหรับการควบคุมม่าน
    if (lux > 38 && !forward_done && !isOpening) {
        openCurtain();
        isOpening = true;
    } else if (lux <= 38 && !backward_done && !isClosing) {
        closeCurtain();
        isClosing = true;
    }

    if (isOpening) {
        if (digitalRead(LIMIT_FORWARD) == LOW) {
            digitalWrite(RELAY_FORWARD, LOW);
            forward_done = true;
            backward_done = false;
            isOpening = false; // รีเซ็ตสถานะ
            Serial.println("เปิดม่านเสร็จ");
        }
    }

    if (isClosing) {
        if (digitalRead(LIMIT_BACKWARD) == LOW) {
            digitalWrite(RELAY_BACKWARD, LOW);
            backward_done = true;
            forward_done = false;
            isClosing = false; // รีเซ็ตสถานะ
            Serial.println("ปิดม่านเสร็จ");
        }
    }

// delay(1000);

  }
  /*if (a == 0) {
    digitalWrite(relaywt,LOW);
    digitalWrite(relayfw,LOW);
    digitalWrite(relaybw,HIGH);
  }
*/
}

int analog_Read(byte ch) {
  boolean s0[16] = {0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1};
  boolean s1[16] = {0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1};
  boolean s2[16] = {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1};

  digitalWrite(S0_PIN, s0[ch]);
  digitalWrite(S1_PIN, s1[ch]);
  digitalWrite(S2_PIN, s2[ch]);
  delay(1);
  return analogRead(Z_PIN);
}

void openCurtain() {
  digitalWrite(RELAY_BACKWARD, LOW);   // ปิดถอยหลัง
  digitalWrite(RELAY_FORWARD, HIGH);   // เปิดไปข้างหน้า

  // while (digitalRead(RELAY_FORWARD) == HIGH) {
  //   delay(50);
  // }

  // หยุดมอเตอร์
  digitalWrite(RELAY_FORWARD, LOW);
  forward_done = true;
  backward_done = false;
  Serial.println("เปิดม่านเสร็จ");
}

void closeCurtain() {
  digitalWrite(RELAY_FORWARD, LOW);    // ปิดไปข้างหน้า
  digitalWrite(RELAY_BACKWARD, HIGH);  // เปิดถอยหลัง

  // while (digitalRead(RELAY_BACKWARD) == HIGH) {
  //   delay(50);
  // }

  // หยุดมอเตอร์
  digitalWrite(RELAY_BACKWARD, LOW);
  backward_done = true;
  forward_done = false;
  Serial.println("ปิดม่านเสร็จ");
}
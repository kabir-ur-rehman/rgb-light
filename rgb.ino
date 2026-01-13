/***************************************************
 * Weather RGB + Auto / Manual / Voice Modes
 * Board: ESP32
 ***************************************************/
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

#define BLYNK_TEMPLATE_ID "TMPL62zB2r6jg"
#define BLYNK_TEMPLATE_NAME "RGB ALEXA"
#define BLYNK_AUTH_TOKEN "XQ3fp-mlNpbgU0zJxAOvNQFtAAz8pZjD"

#define WIFI_SSID     "Mudasir Ali"
#define WIFI_PASSWORD "123456789m"

#define DHTPIN 4
#define DHTTYPE DHT11

#define RED_PIN   14
#define GREEN_PIN 12
#define BLUE_PIN  13

DHT dht(DHTPIN, DHTTYPE);

// ---- Variables ----
int mode = 0;          // 0 = Auto, 1 = Manual
int r = 0, g = 0, b = 0;

// ---- BLYNK HANDLERS ----
BLYNK_WRITE(V0){ mode = param.asInt(); }         // Mode: 0=Auto 1=Manual
BLYNK_WRITE(V1){ b = param.asInt(); }            // Manual Blue
BLYNK_WRITE(V2){ r = param.asInt(); }            // Manual Red
BLYNK_WRITE(V3){ g = param.asInt(); }            // Manual Green
BLYNK_WRITE(V4){ if(param.asInt()==1){ r=255; g=0;   b=0; }} // Voice Red
BLYNK_WRITE(V5){ if(param.asInt()==1){ r=0;   g=0;   b=255; }}// Voice Blue
BLYNK_WRITE(V6){ if(param.asInt()==1){ r=0;   g=255; b=0; }} // Voice Green

void setColor(int rr,int gg,int bb){
  analogWrite(RED_PIN, rr);
  analogWrite(GREEN_PIN, gg);
  analogWrite(BLUE_PIN, bb);
}

void setup() {
  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASSWORD);
  dht.begin();

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
}

void loop() {
  Blynk.run();

  if(mode == 0){  // ---- Auto Mode ----
    float t = dht.readTemperature();
    if(!isnan(t)){
      Blynk.virtualWrite(V7, t);
      if(t <= 28){ r=0; g=0; b=255; }   // Blue if <=28°C
      else       { r=255; g=0; b=0; }  // Red if >28°C
    }
  }
  // Manual mode just uses r,g,b already from app

  setColor(r,g,b);
  delay(500);
}

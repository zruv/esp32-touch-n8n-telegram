#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

const int ledPin = 2;
const int touchPin = 4;
const int threshold = 40; 

const char* ssid = "ssid";
const char* password = "password";
const char* n8nWebhookUrl = "http://192.168.1.x:5678/webhook/aad3060d.....";

void setup(){
  Serial.begin(115200);
  delay(1000);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  int retryCount = 0;
  while (WiFi.status() != WL_CONNECTED && retryCount < 20) {
    delay(500);
    Serial.print(".");
    retryCount++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected to WiFi");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nFailed to connect to WiFi.");
  }
}

void loop(){
  int touchValue = touchRead(touchPin);

  if(touchValue < threshold){
    Serial.println("Touch detected!");
    Serial.println("Touch Value: " + String(touchValue));
    
    digitalWrite(ledPin, HIGH);

    if(WiFi.status() == WL_CONNECTED){
      HTTPClient http;
      
      Serial.println("Sending Request to: " + String(n8nWebhookUrl));
      
      http.begin(n8nWebhookUrl);
      
      int httpResponseCode = http.GET();
      
      if(httpResponseCode > 0){
        Serial.print("HTTP Response code: ");
        Serial.println(httpResponseCode);
        String payload = http.getString();
        Serial.println(payload);
      }
      else{
        Serial.print("Error code: ");
        Serial.println(httpResponseCode);
        Serial.println(http.errorToString(httpResponseCode));
      }
      
      http.end();
    }
    else{
      Serial.println("WiFi Disconnected");
    }

    digitalWrite(ledPin, LOW);
    
    delay(2000); 
  }
  
  delay(50);
}

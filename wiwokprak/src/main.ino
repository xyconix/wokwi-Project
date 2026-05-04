#include <DHT.h>
#include <ESP32Servo.h>

#define DHTPIN 16
#define DHTTYPE DHT22
#define SERVOPIN 26

DHT dht(DHTPIN, DHTTYPE);
Servo myservo;

void setup() {
  Serial.begin(115200);
  dht.begin();

  myservo.setPeriodHertz(50);          
  myservo.attach(SERVOPIN, 500, 2400); 
  myservo.write(0);
}

void loop() {
  float t = dht.readTemperature();

  if (isnan(t)) {
    Serial.println("Gagal membaca suhu dari DHT22");
    delay(1000);
    return;
  }

  Serial.print("Suhu: ");
  Serial.println(t);

  if (t > 32) {
    for (int pos = 0; pos <= 180; pos++) {
      myservo.write(pos);
      delay(5);
    }

    for (int pos = 180; pos >= 0; pos--) {
      myservo.write(pos);
      delay(5);
    }
  } else {
    myservo.write(0);
    delay(500);
  }
}
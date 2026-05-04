#include <DHT.h>
#include <Servo.h>

#define DHTPIN 16     // Digital pin connected to the DHT sensor
#define DHTTYPE DHT22   // DHT 22 (AM2302)
#define SERVOPIN 26    // Digital pin connected to the servo motor

DHT dht(DHTPIN, DHTTYPE);
Servo myservo;

void setup() {
  Serial.begin(9600);
  dht.begin();
  myservo.attach(SERVOPIN);
}

void loop() {
  delay(2000);

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print(" %\t");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" *C");

  // Example: Control servo based on temperature
  if (temperature > 25) {
    myservo.write(90);  // Move servo to 90 degrees if temperature is above 25°C
  } else {
    myservo.write(0);   // Move servo to 0 degrees otherwise
  }
}
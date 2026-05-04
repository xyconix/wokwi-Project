#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <uri/UriBraces.h>

#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""
#define WIFI_CHANNEL 6

WebServer server(80);

const int LED1 = 26;
const int LED2 = 27;

bool led1State = false;
bool led2State = false;

float lastTemperature = 25.5;
float lastHumidity = 60.0;

unsigned long lastSensorReadTime = 0;
const unsigned long SENSOR_READ_INTERVAL = 2000;

static int sensorCounter = 0;

void readAndSendSensorData() {
  float tempVariation = 5.0 * sin(sensorCounter * 0.05) + 2.0 * ((random(100) - 50) / 100.0);
  lastTemperature = 25.0 + tempVariation;

  float humVariation = 15.0 * cos(sensorCounter * 0.03) + 3.0 * ((random(100) - 50) / 100.0);
  lastHumidity = 60.0 + humVariation;

  if (lastTemperature < 15.0) lastTemperature = 15.0;
  if (lastTemperature > 35.0) lastTemperature = 35.0;
  if (lastHumidity < 30.0) lastHumidity = 30.0;
  if (lastHumidity > 90.0) lastHumidity = 90.0;

  sensorCounter++;

  Serial.print("✓ Temperature: ");
  Serial.print(lastTemperature, 1);
  Serial.print(" °C, Humidity: ");
  Serial.print(lastHumidity, 1);
  Serial.println(" %");
}

void sendHtml() {
  String response = R"(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <title>ESP32 IoT Dashboard</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">

  <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0-beta3/css/all.min.css">

  <style>
    * {
      box-sizing: border-box;
      margin: 0;
      padding: 0;
      font-family: 'Segoe UI', sans-serif;
    }

    body {
      background: linear-gradient(135deg, #667eea, #764ba2);
      display: flex;
      justify-content: center;
      padding: 20px;
      color: #333;
    }

    .container {
      width: 100%;
      max-width: 900px;
    }

    h1 {
      text-align: center;
      color: white;
      margin-bottom: 20px;
    }

    .card {
      background: #fff;
      border-radius: 12px;
      padding: 20px;
      margin-bottom: 20px;
      box-shadow: 0 6px 12px rgba(0,0,0,0.1);
    }

    .card-header {
      font-size: 1.4em;
      font-weight: bold;
      margin-bottom: 15px;
      text-align: center;
    }

    .sensor-grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
      gap: 20px;
    }

    .sensor-card {
      background: linear-gradient(135deg, #667eea, #764ba2);
      color: white;
      border-radius: 10px;
      padding: 20px;
      text-align: center;
      transition: transform 0.2s ease;
    }

    .sensor-card:hover {
      transform: translateY(-5px);
    }

    .sensor-icon {
      font-size: 2em;
      margin-bottom: 10px;
    }

    .sensor-label {
      font-size: 0.9em;
      opacity: 0.9;
    }

    .sensor-value {
      font-size: 2.5em;
      font-weight: bold;
      margin: 10px 0;
    }

    .led-grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
      gap: 20px;
      text-align: center;
    }

    .led-box {
      padding: 10px;
    }

    .led-label {
      margin-bottom: 10px;
      font-weight: bold;
    }

    .btn {
      display: inline-block;
      padding: 10px 20px;
      border-radius: 6px;
      text-decoration: none;
      color: white;
      font-weight: bold;
      transition: 0.3s;
    }

    .btn.on {
      background-color: #28a745;
    }

    .btn.on:hover {
      background-color: #218838;
    }

    .btn.off {
      background-color: #444;
    }

    .btn.off:hover {
      background-color: #666;
    }

  </style>

  <script>
    let tempElement, humElement;

    function updateSensorData() {
      fetch('/api/sensor')
        .then(res => res.json())
        .then(data => {
          tempElement.textContent = data.temperature.toFixed(1);
          humElement.textContent = data.humidity.toFixed(1);
        })
        .catch(err => console.error(err));
    }

    window.onload = () => {
      tempElement = document.getElementById('temp');
      humElement = document.getElementById('hum');
      updateSensorData();
      setInterval(updateSensorData, 2000);
    };
  </script>

</head>

<body>

  <div class="container">
    <h1>ESP32 IoT Dashboard</h1>

    <div class="card">
      <div class="card-header">Sensor Real-time</div>

      <div class="sensor-grid">
        <div class="sensor-card">
          <div class="sensor-icon"><i class="fas fa-thermometer-half"></i></div>
          <div class="sensor-label">Temperature</div>
          <div id="temp" class="sensor-value">0.0</div>
          <div>°C</div>
        </div>

        <div class="sensor-card">
          <div class="sensor-icon"><i class="fas fa-tint"></i></div>
          <div class="sensor-label">Humidity</div>
          <div id="hum" class="sensor-value">0.0</div>
          <div>%</div>
        </div>
      </div>
    </div>

    <div class="card">
      <div class="card-header">LED Control</div>

      <div class="led-grid">
        <div class="led-box">
          <div class="led-label">LED 1 (Blue)</div>
          <a href="/toggle/1" class="btn LED1_CLASS">LED1_TEXT</a>
        </div>

        <div class="led-box">
          <div class="led-label">LED 2 (Green)</div>
          <a href="/toggle/2" class="btn LED2_CLASS">LED2_TEXT</a>
        </div>
      </div>
    </div>

  </div>

</body>
</html>
)";

  response.replace("LED1_TEXT", led1State ? "ON" : "OFF");
  response.replace("LED2_TEXT", led2State ? "ON" : "OFF");

  response.replace("LED1_CLASS", led1State ? "on" : "off");
  response.replace("LED2_CLASS", led2State ? "on" : "off");

  server.send(200, "text/html", response);
}

void sendSensorData() {
  Serial.print("API Request: Sending temp=");
  Serial.print(lastTemperature);
  Serial.print(", humidity=");
  Serial.println(lastHumidity);

  String json = "{\"temperature\":" + String(lastTemperature, 2) + ",\"humidity\":" + String(lastHumidity, 2) + "}";

  Serial.print("JSON Response: ");
  Serial.println(json);

  server.send(200, "application/json", json);
}

void setup(void) {
  Serial.begin(115200);
  delay(100);

  Serial.println("\n\n=======================================");
  Serial.println("ESP32 Suhu & Kelembapan Sensor");
  Serial.println("(Simulated Data Mode - Wokwi)");
  Serial.println("=======================================");

  randomSeed(analogRead(0));

  Serial.println("Sensor simulation started");

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, WIFI_CHANNEL);
  Serial.print("\nConnecting to WiFi ");
  Serial.print(WIFI_SSID);
  while (WiFi.status() != WL_CONNECTED) {
    delay(100);
    Serial.print(".");
  }
  Serial.println(" Connected!");

  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  server.on("/", sendHtml);

  server.on("/api/sensor", sendSensorData);

  server.on(UriBraces("/toggle/{}"), []() {
    String led = server.pathArg(0);
    Serial.print("Toggle LED #");
    Serial.println(led);

    switch (led.toInt()) {
      case 1:
        led1State = !led1State;
        digitalWrite(LED1, led1State);
        break;
      case 2:
        led2State = !led2State;
        digitalWrite(LED2, led2State);
        break;
    }

    sendHtml();
  });

  server.begin();
  Serial.println("HTTP server started (http://localhost:8180)");
  Serial.println("\nSensor data will be printed every 2 seconds:");
  Serial.println("=======================================\n");
}

void loop(void) {
  server.handleClient();

  unsigned long currentTime = millis();
  if (currentTime - lastSensorReadTime >= SENSOR_READ_INTERVAL) {
    lastSensorReadTime = currentTime;
    readAndSendSensorData();
  }

  delay(2);
}
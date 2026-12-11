
#include <WiFi.h>
#include <WebServer.h>


const char* ssid = "POTAGIA";
const char* password = "potagia2026";

WebServer server(80);


#define SOIL_SENSOR_PIN 34
#define RELAY_PIN 26

// A adapter selon le module relais
#define RELAY_ON LOW
#define RELAY_OFF HIGH


const int DRY_VALUE = 1730;
const int WET_VALUE = 980;


const unsigned long WATER_DURATION = 10000;

bool pumpRunning = false;
unsigned long pumpStartTime = 0;


struct WaterEvent {
  unsigned long time;
  unsigned long duration;
};

WaterEvent history[10];
int historyCount = 0;


int readSoilSensor() {

  long total = 0;

  for (int i = 0; i < 10; i++) {
    total += analogRead(SOIL_SENSOR_PIN);
    delay(10);
  }

  return total / 10;
}

int getHumidity(int raw) {

  int humidity = map(
    raw,
    DRY_VALUE,
    WET_VALUE,
    0,
    100
  );

  return constrain(humidity, 0, 100);
}


void addHistory(unsigned long duration) {

  if (historyCount < 10) {
    history[historyCount].time = millis();
    history[historyCount].duration = duration;
    historyCount++;
  } else {

    for (int i = 0; i < 9; i++) {
      history[i] = history[i + 1];
    }

    history[9].time = millis();
    history[9].duration = duration;
  }
}


void startPump() {

  if (!pumpRunning) {
    digitalWrite(RELAY_PIN, RELAY_ON);

    pumpRunning = true;
    pumpStartTime = millis();
  }
}

void stopPump() {

  if (pumpRunning) {

    digitalWrite(RELAY_PIN, RELAY_OFF);

    unsigned long duration =
      millis() - pumpStartTime;

    addHistory(duration);

    pumpRunning = false;
  }
}


const char webpage[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html lang="fr">

<head>

<meta charset="UTF-8">

<meta name="viewport"
content="width=device-width, initial-scale=1">

<title>POTAGIA</title>

<style>

* {
  box-sizing: border-box;
}

body {
  margin: 0;
  padding: 20px;
  font-family: Arial, sans-serif;
  background: #edf3ee;
  color: #18372c;
}

.container {
  max-width: 480px;
  margin: auto;
}

header {
  background: #18372c;
  color: white;
  padding: 25px;
  border-radius: 18px;
}

header h1 {
  margin: 0;
  letter-spacing: 3px;
  font-size: 30px;
}

header p {
  color: #a9d9b9;
  letter-spacing: 2px;
  font-size: 12px;
}

.card {
  background: white;
  margin-top: 18px;
  padding: 23px;
  border-radius: 18px;
  box-shadow: 0 4px 15px #0000000c;
}

.label {
  font-size: 12px;
  color: #73877c;
  letter-spacing: 1px;
}

.humidity {
  font-size: 65px;
  font-weight: bold;
  color: #287a50;
  margin: 12px 0;
}

.bar {
  height: 12px;
  background: #e2e9e3;
  border-radius: 20px;
  overflow: hidden;
}

.fill {
  height: 100%;
  width: 0%;
  background: #58a878;
  transition: width 0.4s;
}

button {
  width: 100%;
  padding: 17px;
  border: none;
  border-radius: 12px;
  font-size: 15px;
  font-weight: bold;
  cursor: pointer;
  margin-top: 12px;
}

.water {
  background: #287a50;
  color: white;
}

.stop {
  background: #b83e3e;
  color: white;
}

button:disabled {
  opacity: 0.5;
  cursor: not-allowed;
}

.status {
  margin-top: 15px;
  padding: 12px;
  background: #edf3ee;
  border-radius: 10px;
  text-align: center;
}

.event {
  padding: 13px 0;
  border-bottom: 1px solid #e7eee8;
  font-size: 13px;
}

.small {
  color: #829187;
  font-size: 12px;
}

footer {
  text-align: center;
  margin: 25px;
  color: #829187;
  font-size: 11px;
}

</style>

</head>

<body>

<div class="container">

<header>
  <h1>POTAGIA</h1>
  <p>AUTONOMOUS WATER</p>
  <span>● ESP32 CONNECTED</span>
</header>

<div class="card">

  <div class="label">SOIL MOISTURE</div>

  <div class="humidity">
    <span id="humidity">--</span>%
  </div>

  <div class="bar">
    <div class="fill" id="fill"></div>
  </div>

  <p id="soilStatus" class="small">
    Reading sensor...
  </p>

  <p class="small">
    Raw value: <b id="raw">--</b>
    &nbsp; | &nbsp;
    Voltage: <b id="voltage">--</b> V
  </p>

</div>

<div class="card">

  <div class="label">WATERING CONTROL</div>

  <div class="status" id="pumpStatus">
    Pump OFF
  </div>

  <button class="water" id="waterButton"
  onclick="waterPlant()">
    WATER MY PLANT · 10 SEC
  </button>

  <button class="stop" id="stopButton"
  onclick="stopWater()" disabled>
    STOP PUMP
  </button>

  <h2 id="timer">Ready to water</h2>

</div>

<div class="card">

  <div class="label">WATERING HISTORY</div>

  <h3>Recent watering events</h3>

  <div id="history">
    No watering yet.
  </div>

</div>

<footer>
  POTAGIA · SMART IRRIGATION SYSTEM
</footer>

</div>

<script>

let watering = false;
let endTime = 0;

async function updateData() {

  try {

    const response = await fetch('/data?ts=' + Date.now(), { cache: 'no-store' });
    const data = await response.json();

    document.getElementById('humidity').textContent =
      data.humidity;

    document.getElementById('raw').textContent =
      data.raw;

    document.getElementById('voltage').textContent =
      data.voltage.toFixed(2);

    document.getElementById('fill').style.width =
      data.humidity + '%';

    let message = "Soil moisture normal";

    if (data.humidity < 30) {
      message = "Soil is dry";
    } else if (data.humidity > 75) {
      message = "Soil is very wet";
    }

    document.getElementById('soilStatus').textContent =
      message;

    watering = data.pump;

    document.getElementById('pumpStatus').textContent =
      watering ? "PUMP ON" : "PUMP OFF";

    document.getElementById('waterButton').disabled =
      watering;

    document.getElementById('stopButton').disabled =
      !watering;

    if (watering) {
      endTime = Date.now() + data.remaining;
    } else {
      endTime = 0;
      document.getElementById('timer').textContent =
        "Ready to water";
    }

    updateTimer();

  } catch(error) {
    document.getElementById('pumpStatus').textContent =
      "Connection lost";
  }
}

async function waterPlant() {

  const response = await fetch('/water', {
    method: 'POST'
  });

  if (!response.ok) {
    alert("Unable to start watering.");
  }

  updateData();
}

async function stopWater() {

  await fetch('/stop', {
    method: 'POST'
  });

  updateData();
}

function updateTimer() {

  if (watering && endTime > 0) {

    const remaining = Math.max(
      0,
      Math.ceil((endTime - Date.now()) / 1000)
    );

    document.getElementById('timer').textContent =
      "Watering: " + remaining + " seconds";
  }
}

async function updateHistory() {

  try {

    const response = await fetch('/history');
    const events = await response.json();

    let html = "";

    if (events.length === 0) {
      html = "No watering yet.";
    }

    events.slice().reverse().forEach(event => {

      html += `
        <div class="event">
          <b>Watering completed</b>
          <br>
          <span class="small">
            ${event.age} ago ·
            ${event.duration} seconds
          </span>
        </div>
      `;
    });

    document.getElementById('history').innerHTML =
      html;

  } catch(error) {
    console.log("History unavailable");
  }
}

setInterval(updateData, 1000);
setInterval(updateHistory, 5000);
setInterval(updateTimer, 250);

updateData();
updateHistory();

</script>

</body>
</html>

)rawliteral";


void handleRoot() {

  server.send_P(
    200,
    "text/html",
    webpage
  );
}

void handleData() {

  int raw = readSoilSensor();

  int humidity = getHumidity(raw);
  Serial.print("Capteur GPIO34 - brut: ");
  Serial.print(raw);
  Serial.print(" | humidite: ");
  Serial.print(humidity);
  Serial.println(" %");

  float voltage = raw * 3.3 / 4095.0;

  unsigned long remaining = 0;

  if (pumpRunning) {
    unsigned long elapsed = millis() - pumpStartTime;

    if (elapsed < WATER_DURATION) {
      remaining = WATER_DURATION - elapsed;
    }
  }

  String json = "{";

  json += "\"raw\":" + String(raw) + ",";
  json += "\"humidity\":" + String(humidity) + ",";
  json += "\"voltage\":" + String(voltage, 2) + ",";
  json += "\"pump\":" + String(pumpRunning ? "true" : "false") + ",";
  json += "\"remaining\":" + String(remaining);

  json += "}";

  server.send(200, "application/json", json);
}

void handleWater() {

  if (pumpRunning) {
    server.send(409, "text/plain", "Pump already running");
    return;
  }

  startPump();

  server.send(200, "text/plain", "Watering started");
}

void handleStop() {

  stopPump();

  server.send(200, "text/plain", "Pump stopped");
}

void handleHistory() {

  String json = "[";

  for (int i = 0; i < historyCount; i++) {

    if (i > 0) json += ",";

    unsigned long age =
      (millis() - history[i].time) / 1000;

    json += "{";
    json += "\"age\":\"" + String(age / 60) + " min ago\",";
    json += "\"duration\":" + String(
      (history[i].duration + 999) / 1000
    );
    json += "}";
  }

  json += "]";

  server.send(200, "application/json", json);
}


void setup() {

  Serial.begin(115200);

  analogReadResolution(12);
  analogSetPinAttenuation(SOIL_SENSOR_PIN, ADC_11db);

  // Initialiser le relais en position OFF
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);
  digitalWrite(RELAY_PIN, RELAY_OFF);

  // Creation Wi-Fi
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("=== POTAGIA ===");

  Serial.print("WiFi: ");
  Serial.println(ssid);

  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  // Pages Web
  server.on("/", HTTP_GET, handleRoot);
  server.on("/data", HTTP_GET, handleData);
  server.on("/water", HTTP_POST, handleWater);
  server.on("/stop", HTTP_POST, handleStop);
  server.on("/history", HTTP_GET, handleHistory);

  server.begin();

  Serial.println("POTAGIA SERVER READY");
}


void loop() {

  server.handleClient();

  // Arret automatique apres 30 secondes
  if (pumpRunning &&
      millis() - pumpStartTime >= WATER_DURATION) {

    stopPump();

    Serial.println("Watering completed");
  }
}

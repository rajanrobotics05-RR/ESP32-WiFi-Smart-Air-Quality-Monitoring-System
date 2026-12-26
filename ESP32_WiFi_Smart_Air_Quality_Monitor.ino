
#include <WiFi.h>
#include <WebServer.h>

// ---------------- Wi-Fi Access Point ----------------
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// ---------------- GPIO Connections ----------------
#define MQ135_PIN 34
#define LED_PIN   18
#define BUZZER_PIN 19

// ---------------- Settings ----------------
int warningThreshold = 1800;

int sensorRawValue = 0;
bool warningActive = false;

unsigned long lastReadTime = 0;
const unsigned long READ_INTERVAL = 1000;

// ---------------- Web Server ----------------
WebServer server(80);

// ---------------- Dashboard ----------------
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics Air Quality Monitor</title>

<style>
body {
  margin:0;
  padding:15px;
  background:#101820;
  color:white;
  font-family:Arial,sans-serif;
  text-align:center;
}
.container {
  max-width:470px;
  margin:auto;
}
.header,.card {
  background:#1e2b38;
  padding:18px;
  margin:14px 0;
  border-radius:14px;
}
h2 { color:#ff4545; }
.value {
  font-size:42px;
  color:#42d9ff;
  font-weight:bold;
  margin:15px;
}
.status {
  padding:12px;
  border-radius:8px;
  font-weight:bold;
  background:#176b45;
}
.warning {
  background:#a52a2a;
}
input[type=range] {
  width:90%;
}
button {
  padding:12px 22px;
  background:#1769aa;
  color:white;
  border:0;
  border-radius:8px;
  font-size:16px;
}
.small {
  color:#b8c8d8;
  font-size:13px;
}
.footer {
  color:#aaa;
  font-size:13px;
  margin-top:20px;
}
</style>
</head>

<body>
<div class="container">

<div class="header">
<h2>RAJAN ROBOTICS</h2>
<h3>Wi-Fi Smart Air Quality Monitor</h3>
<p class="small">ESP32 + MQ-135</p>
</div>

<div class="card">
<h3>Raw Sensor Reading</h3>
<div class="value" id="reading">----</div>
<p class="small">ESP32 ADC reading (0–4095)</p>
</div>

<div class="card">
<h3>Monitoring Status</h3>
<div class="status" id="status">Connecting...</div>
<p class="small" id="alertText">Waiting for sensor data</p>
</div>

<div class="card">
<h3>Warning Threshold</h3>
<input type="range" id="threshold"
min="100" max="4000" value="1800"
oninput="showThreshold()">

<p>Threshold: <b id="thresholdValue">1800</b></p>

<button onclick="setThreshold()">UPDATE THRESHOLD</button>
</div>

<div class="card">
<h3>Alert Outputs</h3>
<p id="ledStatus">LED: --</p>
<p id="buzzerStatus">Buzzer: --</p>
</div>

<p class="small">
This is an experimental sensor indicator, not a certified AQI meter.
</p>

<div class="footer">
Vision to Reality<br>
Rajan Robotics
</div>

</div>

<script>
function showThreshold() {
  document.getElementById('thresholdValue').innerText =
    document.getElementById('threshold').value;
}

async function setThreshold() {
  const value = document.getElementById('threshold').value;

  try {
    const response = await fetch('/threshold?value=' + value);

    if (!response.ok) throw new Error();

    document.getElementById('alertText').innerText =
      'Warning threshold updated';

    updateData();

  } catch(error) {
    document.getElementById('alertText').innerText =
      'Unable to update threshold';
  }
}

async function updateData() {
  try {
    const response = await fetch('/data');

    if (!response.ok) throw new Error();

    const data = await response.json();

    document.getElementById('reading').innerText =
      data.raw;

    document.getElementById('threshold').value =
      data.threshold;

    document.getElementById('thresholdValue').innerText =
      data.threshold;

    const status = document.getElementById('status');

    if (data.warning) {
      status.innerText = 'WARNING – THRESHOLD EXCEEDED';
      status.className = 'status warning';
      document.getElementById('alertText').innerText =
        'Experimental warning activated';
    } else {
      status.innerText = 'NORMAL – BELOW THRESHOLD';
      status.className = 'status';
      document.getElementById('alertText').innerText =
        'Reading is below the selected threshold';
    }

    document.getElementById('ledStatus').innerText =
      'LED: ' + (data.led ? 'ON' : 'OFF');

    document.getElementById('buzzerStatus').innerText =
      'Buzzer: ' + (data.buzzer ? 'ON' : 'OFF');

  } catch(error) {
    document.getElementById('status').innerText =
      'Connection error';
  }
}

updateData();
setInterval(updateData, 2000);
</script>

</body>
</html>
)rawliteral";

// ---------------- Read Sensor ----------------
void readSensor() {

  sensorRawValue = analogRead(MQ135_PIN);

  warningActive =
    sensorRawValue >= warningThreshold;

  digitalWrite(
    LED_PIN,
    warningActive ? HIGH : LOW
  );

  digitalWrite(
    BUZZER_PIN,
    warningActive ? HIGH : LOW
  );

  Serial.print("MQ-135 raw ADC: ");
  Serial.print(sensorRawValue);

  Serial.print(" | Threshold: ");
  Serial.print(warningThreshold);

  Serial.print(" | Warning: ");
  Serial.println(warningActive ? "YES" : "NO");
}

// ---------------- Dashboard ----------------
void handleRoot() {
  server.send_P(200, "text/html", webpage);
}

// ---------------- Sensor Data API ----------------
void handleData() {

  String json = "{";

  json += "\"raw\":";
  json += String(sensorRawValue);

  json += ",\"threshold\":";
  json += String(warningThreshold);

  json += ",\"warning\":";
  json += warningActive ? "true" : "false";

  json += ",\"led\":";
  json += warningActive ? "true" : "false";

  json += ",\"buzzer\":";
  json += warningActive ? "true" : "false";

  json += "}";

  server.send(200, "application/json", json);
}

// ---------------- Threshold API ----------------
void handleThreshold() {

  if (!server.hasArg("value")) {
    server.send(400, "text/plain", "Missing threshold");
    return;
  }

  int value = server.arg("value").toInt();

  if (value < 100 || value > 4000) {
    server.send(400, "text/plain", "Invalid threshold");
    return;
  }

  warningThreshold = value;

  readSensor();

  server.send(
    200,
    "text/plain",
    "Threshold updated"
  );
}

// ---------------- Setup ----------------
void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  analogReadResolution(12);
  analogSetPinAttenuation(MQ135_PIN, ADC_11db);

  Serial.println();
  Serial.println("RAJAN ROBOTICS");
  Serial.println("ESP32 Wi-Fi Smart Air Quality Monitor");

  Serial.println("Allow MQ-135 sensor to warm up and stabilize.");

  // Start Wi-Fi Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("Wi-Fi Access Point Started");

  Serial.print("SSID: ");
  Serial.println(ssid);

  Serial.print("Dashboard: http://");
  Serial.println(WiFi.softAPIP());

  // Start web server
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.on("/threshold", handleThreshold);

  server.begin();

  Serial.println("Web server started");
}

// ---------------- Main Loop ----------------
void loop() {

  server.handleClient();

  if (millis() - lastReadTime >= READ_INTERVAL) {

    lastReadTime = millis();
    readSensor();
  }
}

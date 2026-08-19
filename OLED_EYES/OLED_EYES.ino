// Include necessary libraries
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <LiquidCrystal_I2C.h>
#include <NewPing.h>  // For ultrasonic sensor (install via Arduino Library Manager)

// Define pins
#define RAIN_SENSOR_PIN D5    // Rain drop sensor digital pin
#define BUZZER_PIN D6         // Buzzer pin
#define TRIGGER_PIN D7        // Ultrasonic trigger pin
#define ECHO_PIN D8           // Ultrasonic echo pin
#define MAX_DISTANCE 200      // Max distance for ultrasonic (in cm)
#define FLOOD_THRESHOLD 6    // Flood if distance < 10 cm (adjust as needed)

// WiFi credentials (replace with your own)
const char* ssid = "Freewifi";
const char* password = "12345678";

// Initialize objects
NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);
LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C address 0x27, 16x2 LCD
ESP8266WebServer server(80);

// Global variables for status
bool rainDetected = false;
bool floodDetected = false;
unsigned int distance = 0;

void setup() {
  // Initialize serial for debugging
  Serial.begin(115200);

  // Initialize pins
  pinMode(RAIN_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("IOT FLOOD");
  lcd.setCursor(0,1);
  lcd.print("MONITORING");
  // Connect to WiFi
  WiFi.begin(ssid, password);
  delay(1000);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  
  Serial.print("Connected to WiFi. IP: ");
  Serial.println(WiFi.localIP());
  delay(2000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IP: ");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());
  delay(10000);
  // Set up web server routes
  server.on("/", handleRoot);
  server.on("/data", handleData);  // New endpoint for JSON data
  server.begin();
  Serial.println("Web server started");
}

void loop() {
  // Handle web server
  server.handleClient();

  // Read rain sensor (LOW means rain detected, assuming active-low sensor)
  rainDetected = (digitalRead(RAIN_SENSOR_PIN) == LOW);

  // Read ultrasonic distance
  distance = sonar.ping_cm();
  floodDetected = (distance > 0 && distance < FLOOD_THRESHOLD);  // Ignore 0 (no echo)

  // Update LCD
  updateLCD();

  // Trigger buzzer if rain or flood
  if (rainDetected || floodDetected) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(500);  // Buzz for 0.5s
    digitalWrite(BUZZER_PIN, LOW);
    delay(500);  // Pause
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  delay(100);  // Small delay for stability
}

void updateLCD() {
  lcd.clear();
  lcd.setCursor(0, 0);
  if (rainDetected) {
    lcd.print("Rain: Detected");
  } else {
    lcd.print("Rain: None");
  }
  lcd.setCursor(0, 1);
  lcd.print("Water Level: ");
  lcd.print(distance);
  lcd.print(" cm");
}

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>IoT Flood & Rain Monitor</title>
  <style>
    * {
      margin: 0;
      padding: 0;
      box-sizing: border-box;
    }
    
    body {
      font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
      background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
      min-height: 100vh;
      display: flex;
      justify-content: center;
      align-items: center;
      padding: 20px;
    }
    
    .container {
      background: white;
      border-radius: 20px;
      box-shadow: 0 20px 60px rgba(0, 0, 0, 0.3);
      max-width: 600px;
      width: 100%;
      padding: 40px;
      animation: fadeIn 0.5s ease-in;
    }
    
    @keyframes fadeIn {
      from { opacity: 0; transform: translateY(20px); }
      to { opacity: 1; transform: translateY(0); }
    }
    
    h1 {
      color: #333;
      text-align: center;
      margin-bottom: 10px;
      font-size: 28px;
    }
    
    .subtitle {
      text-align: center;
      color: #666;
      margin-bottom: 30px;
      font-size: 14px;
    }
    
    .card {
      background: #f8f9fa;
      border-radius: 15px;
      padding: 25px;
      margin-bottom: 20px;
      transition: transform 0.3s ease, box-shadow 0.3s ease;
    }
    
    .card:hover {
      transform: translateY(-5px);
      box-shadow: 0 10px 25px rgba(0, 0, 0, 0.1);
    }
    
    .card-header {
      display: flex;
      align-items: center;
      margin-bottom: 15px;
    }
    
    .icon {
      width: 50px;
      height: 50px;
      border-radius: 50%;
      display: flex;
      align-items: center;
      justify-content: center;
      font-size: 24px;
      margin-right: 15px;
    }
    
    .card-title {
      font-size: 18px;
      font-weight: 600;
      color: #333;
    }
    
    .card-value {
      font-size: 32px;
      font-weight: bold;
      margin: 10px 0;
    }
    
    .card-label {
      font-size: 14px;
      color: #666;
    }
    
    .status-safe {
      color: #28a745;
      background: #d4edda;
    }
    
    .status-danger {
      color: #dc3545;
      background: #f8d7da;
    }
    
    .status-info {
      color: #17a2b8;
      background: #d1ecf1;
    }
    
    .pulse {
      animation: pulse 2s infinite;
    }
    
    @keyframes pulse {
      0%, 100% { opacity: 1; }
      50% { opacity: 0.6; }
    }
    
    .footer {
      text-align: center;
      margin-top: 20px;
      color: #999;
      font-size: 12px;
    }
    
    .last-update {
      text-align: center;
      color: #666;
      font-size: 14px;
      margin-top: 20px;
    }
    
    @media (max-width: 480px) {
      .container {
        padding: 20px;
      }
      
      h1 {
        font-size: 24px;
      }
      
      .card-value {
        font-size: 28px;
      }
    }
  </style>
</head>
<body>
  <div class="container">
    <h1>🌧️ IoT Flood & Rain Monitor</h1>
    <p class="subtitle">Real-time Environmental Monitoring System</p>
    
    <div class="card">
      <div class="card-header">
        <div class="icon" id="rainIcon">☔</div>
        <div class="card-title">Rain Status</div>
      </div>
      <div class="card-value" id="rainStatus">Loading...</div>
      <div class="card-label">Current Rain Detection</div>
    </div>
    
    <div class="card">
      <div class="card-header">
        <div class="icon" id="floodIcon">🌊</div>
        <div class="card-title">Flood Status</div>
      </div>
      <div class="card-value" id="floodStatus">Loading...</div>
      <div class="card-label">Current Flood Detection</div>
    </div>
    
    <div class="card">
      <div class="card-header">
        <div class="icon status-info">📏</div>
        <div class="card-title">Water Level</div>
      </div>
      <div class="card-value status-info" id="waterLevel">-- cm</div>
      <div class="card-label">Distance Measurement</div>
    </div>
    
    <div class="last-update">Last updated: <span id="lastUpdate">--</span></div>
    <div class="footer">Auto-refresh every 2 seconds</div>
  </div>

  <script>
    function updateData() {
      fetch('/data')
        .then(response => response.json())
        .then(data => {
          // Update rain status
          const rainStatus = document.getElementById('rainStatus');
          const rainIcon = document.getElementById('rainIcon');
          if (data.rain) {
            rainStatus.textContent = 'DETECTED';
            rainStatus.className = 'card-value status-danger pulse';
            rainIcon.className = 'icon status-danger pulse';
          } else {
            rainStatus.textContent = 'None';
            rainStatus.className = 'card-value status-safe';
            rainIcon.className = 'icon status-safe';
          }
          
          // Update flood status
          const floodStatus = document.getElementById('floodStatus');
          const floodIcon = document.getElementById('floodIcon');
          if (data.flood) {
            floodStatus.textContent = 'DETECTED';
            floodStatus.className = 'card-value status-danger pulse';
            floodIcon.className = 'icon status-danger pulse';
          } else {
            floodStatus.textContent = 'None';
            floodStatus.className = 'card-value status-safe';
            floodIcon.className = 'icon status-safe';
          }
          
          // Update water level
          document.getElementById('waterLevel').textContent = data.distance + ' cm';
          
          // Update timestamp
          const now = new Date();
          document.getElementById('lastUpdate').textContent = now.toLocaleTimeString();
        })
        .catch(error => {
          console.error('Error fetching data:', error);
        });
    }
    
    // Update immediately on load
    updateData();
    
    // Auto-refresh every 2 seconds
    setInterval(updateData, 2000);
  </script>
</body>
</html>
)rawliteral";
  
  server.send(200, "text/html", html);
}

void handleData() {
  String json = "{";
  json += "\"rain\":" + String(rainDetected ? "true" : "false") + ",";
  json += "\"flood\":" + String(floodDetected ? "true" : "false") + ",";
  json += "\"distance\":" + String(distance);
  json += "}";
  server.send(200, "application/json", json);
}
#include <OneWire.h>
#include <DallasTemperature.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <PID_v1_bc.h>

#define ONE_WIRE_BUS 4  // DS18B20 Data Pin
#define RELAY_PIN 5     // Relay control pin

#define TIMESTEP_MS 2000 // time step between reads in ms

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

double tempThresholdLow = 22.0;  // Turn heating ON
double tempThresholdHigh = 26.0; // Turn heating OFF

//variables for webserver
double temperature = 0;
bool relayStatus = false;

// PID variables
//setpoint set to the middle of acceptable range
double setpoint = (tempThresholdLow + tempThresholdHigh) / 2;
//output is set in manageTemp()
double output;
double Kp = 30, Ki = 2, Kd = 0;
PID pid(&temperature, &output, &setpoint, Kp, Ki, Kd, DIRECT);


const bool PIDMODE = true;
const char* ssid = "YOUR_WIFI_NAME";       
const char* password = "YOUR_WIFI_PASSWORD"; 

// Web server and WebSocket
AsyncWebServer server(80);
AsyncWebSocket ws("/ws");




// WebSocket message handler
void onWebSocketMessage(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    Serial.println("WebSocket client connected");
  } else if (type == WS_EVT_DISCONNECT) {
    Serial.println("WebSocket client disconnected");
  }
}

// Function to send temperature and relay status via WebSocket
void sendWebSocketData() {
  String json = "{";
  json += "\"temperature\":" + String(temperature) + ",";
  json += "\"relay\":" + String(relayStatus ? "true" : "false");
  json += ",\"time\":" + String(millis()/1000);
  json += "}";
  ws.textAll(json); // Send the data to all connected clients
}

bool isTemperatureReasonable(float temp){
  const float minReasonableTemp = 5.0;
  const float maxReasonableTemp = 40;

  if(temp < minReasonableTemp){
    return false;
  }
  if(temp > maxReasonableTemp){
    return false;
  }
  return true;
}


void switchHeater(int state){
  digitalWrite(RELAY_PIN, state);
  relayStatus=(bool)state;
}

void manageTemp(float temperature){

  if (!PIDMODE){
    if (temperature < tempThresholdLow) {
      switchHeater(HIGH);
    } 
    else if (temperature > tempThresholdHigh) {
      switchHeater(LOW);
    }
    }else{
      pid.Compute();
      //Serial.println(output);
      //Serial.print("PID output:"); Serial.println(output);
      if (output > 128) {
        switchHeater(HIGH);
    } else {
        switchHeater(LOW);
    }
  }
  Serial.print(temperature);
  Serial.print(",");
  Serial.print((int)relayStatus);

  if(PIDMODE){
    Serial.print(","); Serial.println(output);
  } else
  Serial.println();
}

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);  // Start with heating off
  Serial.begin(115200);
  sensors.begin();
  setupServer();

  Serial.print("Temperature:,Heating:");
  if(PIDMODE){
    
    pid.SetMode(AUTOMATIC);
    pid.SetOutputLimits(0, 255);
    Serial.println(",Pid:");    
  } else
    Serial.println("");    
}


void setupServer(){
    // Wi-Fi Setup
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("Connected. IP: ");
  Serial.println(WiFi.localIP());

  // WebSocket setup
  ws.onEvent(onWebSocketMessage);
  server.addHandler(&ws);

  // Web server route to serve the HTML page
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    String html = "<!DOCTYPE html><html><head><title>ESP32 Temperature Controller</title>";
    html += "<script>";
    html += "var ws = new WebSocket('ws://' + window.location.host + '/ws');";
    html += "ws.onmessage = function(event) {";
    html += "  var data = JSON.parse(event.data);";
    html += "  document.getElementById('temperature').innerText = data.temperature + ' °C';";
    html += "  document.getElementById('relay').innerText = data.relay ? 'ON' : 'OFF';";
    html += "  document.getElementById('time').innerText = data.time";
    html += "};";
    html += "</script></head><body>";
    html += "<h1>ESP32 Temperature Controller</h1>";
    html += "<p>Temperature: <span id='temperature'>-- °C</span></p>";
    html += "<p>Relay Status: <span id='relay'>--</span></p>";
    html += "<p>Time: <span id='time'>--</span></p>";
    html += "</body></html>";
    request->send(200, "text/html", html);
  });

  // Start the server
  server.begin();
}

void loop() {
  sensors.requestTemperatures(); 
  temperature = sensors.getTempCByIndex(0);
  if(isTemperatureReasonable(temperature)){
    manageTemp(temperature);
  }else{
    switchHeater(LOW);
  }
  // Send WebSocket updates
  sendWebSocketData();

  delay(TIMESTEP_MS); 
}

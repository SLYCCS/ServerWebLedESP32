#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "claudiu";      
const char* password = "claudiu"; 


const int ledPin = 2;  
                       

WebServer server(80);

// Variables para el parpadeo
bool blinking = false;
unsigned long previousMillis = 0;
const long blinkInterval = 500;
bool ledState = LOW;

void setup() {
  Serial.begin(115200);

  // Configurar el pin del LED como salida
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  
  Serial.println();
  Serial.print("Conectando a ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("");
  Serial.println("WiFi conectado!");
  Serial.print("Dirección IP: ");
  Serial.println(WiFi.localIP());
  Serial.println("Usa esta IP en la página web");
  
  // Configurar rutas 
  server.on("/", handleRoot);
  server.on("/on", handleLedOn);
  server.on("/off", handleLedOff);
  server.on("/blink", handleBlink);

  server.enableCORS(true);
  
  server.begin();
  Serial.println("Servidor HTTP iniciado");
}

void loop() {
  server.handleClient();
  
  // Manejar parpadeo del LED
  if (blinking) {
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= blinkInterval) {
      previousMillis = currentMillis;
      ledState = !ledState;
      digitalWrite(ledPin, ledState);
    }
  }
}

// Página principal del html
void handleRoot() {
  String html = "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
  html += "<title>ESP32 LED Control</title></head><body>";
  html += "<h1>Control LED ESP32</h1>";
  html += "<p>LED state: ";
  html += (digitalRead(ledPin) == HIGH) ? "ON" : "OFF";
  html += "</p>";
  html += "<p><a href='/on'>Turn ON</a></p>";
  html += "<p><a href='/off'>Turn OFF</a></p>";
  html += "<p><a href='/blink'>Blink</a></p>";
  html += "</body></html>";
  
  server.send(200, "text/html", html);
}

// Encender LED
void handleLedOn() {
  blinking = false;
  digitalWrite(ledPin, HIGH);
  Serial.println("LED ON");
  server.send(200, "text/plain", "LED ON");
}

// Apagar el LED
void handleLedOff() {
  blinking = false;
  digitalWrite(ledPin, LOW);
  Serial.println("LED OFF");
  server.send(200, "text/plain", "LED OFF");
}

// Parpadear LED
void handleBlink() {
  blinking = true;
  previousMillis = millis();
  Serial.println("LED BLINKING");
  server.send(200, "text/plain", "LED BLINKING");
}

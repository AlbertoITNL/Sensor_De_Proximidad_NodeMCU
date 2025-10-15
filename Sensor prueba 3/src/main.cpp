#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ======== CONFIGURA TU WIFI ========
const char* ssid = "Mega_2.4G_4226";        // Cambia por tu red WiFi
const char* password = "FP36Y3N7"; // Cambia por tu contraseña

// ======== CONFIGURACIÓN DE PINES ========
#define TRIG_PIN D4   // GPIO2
#define ECHO_PIN D5   // GPIO14

// ======== VARIABLES GLOBALES ========
const float ALTURA_TANQUE = 20.0;  // Altura del tanque en cm
ESP8266WebServer server(80);

// ======== FUNCIÓN DE MEDICIÓN ========
float medirDistancia() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duracion = pulseIn(ECHO_PIN, HIGH);
  float distancia = duracion * 0.034 / 2.0;  // cm
  return distancia;
}

// ======== GENERAR PÁGINA HTML ========
String generarHTML(float distancia, float porcentaje) {
  String html = "<!DOCTYPE html><html><head><meta http-equiv='refresh' content='2'>";
  html += "<title>Simulación HC-SR04 - ESP8266</title>";
  html += "<style>";
  html += "body{font-family:Arial;text-align:center;background:#eef;}";
  html += ".tanque{width:200px;height:300px;margin:20px auto;border:3px solid #333;";
  html += "position:relative;background:#fff;border-radius:10px;}";
  html += ".nivel{position:absolute;bottom:0;width:100%;background:#00bfff;";
  html += "border-radius:0 0 10px 10px;transition:height 0.5s;}";
  html += "</style></head><body>";
  html += "<h1>Simulación con HC-SR04</h1>";
  html += "<p><b>Distancia:</b> " + String(distancia, 2) + " cm</p>";
  html += "<p><b>Nivel del tanque:</b> " + String(porcentaje, 1) + "%</p>";
  html += "<div class='tanque'><div class='nivel' style='height:" + String(porcentaje * 3) + "px;'></div></div>";
  html += "<p><i>Actualizando cada 2 segundos...</i></p>";
  html += "</body></html>";
  return html;
}

// ======== MANEJADOR WEB ========
void handleRoot() {
  float distancia = medirDistancia();
  if (distancia > ALTURA_TANQUE) distancia = ALTURA_TANQUE;
  if (distancia < 0) distancia = 0;

  float porcentaje = (1.0 - (distancia / ALTURA_TANQUE)) * 100.0;
  server.send(200, "text/html", generarHTML(distancia, porcentaje));
}

// ======== SETUP ========
void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println();
  Serial.println("Conectando a WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado!");
  Serial.print("IP local: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
  Serial.println("Servidor Web iniciado.");
}

// ======== LOOP ========
void loop() {
  server.handleClient();
}

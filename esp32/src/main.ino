#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

const char* ssid = "TU_WIFI";
const char* password = "TU_PASSWORD";

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

// Evento cuando pasa algo en el WebSocket
void onWsEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, 
               AwsEventType type, void *arg, uint8_t *data, size_t len) 
{
  switch (type) {
    case WS_EVT_CONNECT:
      Serial.println("Cliente conectado");
      break;

    case WS_EVT_DISCONNECT:
      Serial.println("Cliente desconectado");
      break;

    case WS_EVT_DATA:
      Serial.print("Mensaje recibido: ");
      for(size_t i=0; i<len; i++){
        Serial.print((char)data[i]);
      }
      Serial.println();
      break;

    default:
      break;
  }
}

void setup() {
  Serial.begin(115200);

  // Conectarse al WiFi
  WiFi.begin(ssid, password);
  Serial.println("Conectando a WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado!");
  Serial.print("IP del ESP32: ");
  Serial.println(WiFi.localIP());

  // Iniciar websocket
  ws.onEvent(onWsEvent);
  server.addHandler(&ws);

  // Iniciar servidor
  server.begin();

  // Timer: enviar un mensaje cada 2 segundos
}

void loop() {
  ws.textAll("Hola desde ESP32!");   // Envía mensaje a todos los clientes
  delay(2000);
}
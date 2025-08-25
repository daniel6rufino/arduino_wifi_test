#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>


const char* ssid = "Web DS 2G";
const char* password = "03726080";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  Serial.print("Conectando ao WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConectado!");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) { 
    HTTPClient http;

    // recebe GET e devolve a mensagem
   WiFiClient client;
   http.begin(client, "http://httpbin.org/get?mensagem=OlaESP8266");

    int httpCode = http.GET();  // faz a requisição GET

    if (httpCode > 0) {
      Serial.printf("Código HTTP: %d\n", httpCode);
      String payload = http.getString();
      Serial.println("Resposta do servidor:");
      Serial.println(payload);
    } else {
      Serial.printf("Erro na requisição: %s\n", http.errorToString(httpCode).c_str());
    }

    http.end();
  }

  delay(10000);  // espera 10s antes de enviar de novo
}
#include <SPI.h>
#include <Ethernet.h>

// === AJUSTA ESTAS IPs A TU RED ===
const char* HOST_PC   = "192.168.100.13";     // IP Wi-Fi de tu PC (Logstash)
const uint16_t PORT_PC = 8080;                // Logstash HTTP
IPAddress ARD_IP(192,168,100,88);             // IP estática libre para el Arduino
IPAddress GW    (192,168,100,1);              // Router / Gateway
IPAddress DNS   (192,168,100,1);
IPAddress MASK  (255,255,255,0);

// Para prueba física: intenta HTTP al router (casi siempre 192.168.100.1:80)
IPAddress ROUTER_IP(192,168,100,1);
const uint16_t ROUTER_PORT = 80;

byte mac[] = {0xDE,0xAD,0xBE,0xEF,0xFE,0xED};
EthernetClient client;

void setup() {
  Serial.begin(115200);
  delay(800);

  pinMode(4, OUTPUT); digitalWrite(4, HIGH); // desactiva SD
  Ethernet.init(10);                         // CS del W5100

  if (Ethernet.begin(mac) == 0) {
    Serial.println("DHCP fallo, usando IP estatica...");
    Ethernet.begin(mac, ARD_IP, DNS, GW, MASK);
  }
  delay(1200);

  Serial.print("IP Arduino: "); Serial.println(Ethernet.localIP());
}

// Construye payload JSON simple
String makePayload() {
  float t = 20.0 + (analogRead(A0) % 100) / 10.0;
  float h = 0.40 + (analogRead(A1) % 30) / 100.0;
  String p = "{\"sensor_id\":\"s-arduino-01\",\"site\":\"plant-1\",";
  p += "\"temperature\":" + String(t,2) + ",";
  p += "\"humidity\":"    + String(h,2) + "}";
  return p;
}

bool tryConnectAndPost(const char* host, uint16_t port, const String& payload) {
  Serial.print("Conectando a "); Serial.print(host); Serial.print(":"); Serial.println(port);
  if (!client.connect(host, port)) {
    Serial.println("Fallo conexion");
    return false;
  }
  Serial.println("Conectado, enviando...");
  client.print("POST / HTTP/1.1\r\n");
  client.print("Host: "); client.print(host); client.print(":"); client.print(port); client.print("\r\n");
  client.print("Content-Type: application/json\r\n");
  client.print("Connection: close\r\n");
  client.print("Content-Length: "); client.print(payload.length()); client.print("\r\n\r\n");
  client.print(payload);

  unsigned long t0 = millis();
  while (client.connected() && millis() - t0 < 2000) {
    while (client.available()) client.read(); // descarta respuesta
  }
  client.stop();
  Serial.println("Hecho.\n");
  return true;
}

bool tryConnectTo(IPAddress ip, uint16_t port) {
  Serial.print("Conectando a "); Serial.print(ip); Serial.print(":"); Serial.println(port);
  if (!client.connect(ip, port)) { Serial.println("Fallo conexion\n"); return false; }
  client.print("GET / HTTP/1.0\r\n\r\n");
  unsigned long t0 = millis();
  while (client.connected() && millis() - t0 < 1000) {
    while (client.available()) client.read();
  }
  client.stop();
  Serial.println("Hecho.\n");
  return true;
}

void loop() {
  // 1) Sanity check: probar conexión al router (80)
  if (!tryConnectTo(ROUTER_IP, ROUTER_PORT)) {
    // Si ni al router conecta, es enlace/cable/puerto: cambia cable/puerto del router
    delay(2000);
    return;
  }

  // 2) Enviar a Logstash (PC:8080)
  String payload = makePayload();
  tryConnectAndPost(HOST_PC, PORT_PC, payload);

  delay(2000);
}

#include <SPI.h>
#include <MFRC522.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <WiFi.h>
#include <time.h>
#include <HTTPClient.h> // <-- Librería para enviar datos a Python

// --- INCLUIR FUENTES SUAVES ---
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>

// --- CREDENCIALES WIFI ---
const char* ssid = "Invitados Rivas"; 
const char* password = "2105FrK@";

// --- DIRECCIÓN DEL SERVIDOR PYTHON ---
// Dirección IP exacta de tu computadora ejecutando Flask
String serverName = "http://192.168.0.238:5050/registro"; 

// --- CONFIGURACIÓN DEL RELOJ (UTC-5 AMBATO, ECUADOR) ---
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = -18000; 
const int   daylightOffset_sec = 0;

// --- PINES DE HARDWARE ---
#define TFT_CS     15
#define TFT_DC     2
#define TFT_RST    4
#define TFT_BLK    32
#define RFID_SS    5  
#define RFID_RST   17 
#define LED_POWER  26
#define LED_STATUS 27

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
MFRC522 mfrc522(RFID_SS, RFID_RST);

struct Usuario {
  String uid;
  String nombre;
};

// Base de datos local temporal para mostrar el nombre rápido en pantalla
Usuario usuariosPermitidos[] = {
  {"23 A9 D1 9F", "Ing. Daniela Resabala"},
  {"83 F4 8B 12", "UIng. Paul Flores"} 
};
const int numUsuarios = sizeof(usuariosPermitidos) / sizeof(usuariosPermitidos[0]);

unsigned long tiempoAnterior = 0;

void setup() {
  Serial.begin(115200);

  pinMode(LED_POWER, OUTPUT);
  pinMode(LED_STATUS, OUTPUT);
  pinMode(TFT_BLK, OUTPUT);
  digitalWrite(LED_POWER, HIGH); 
  digitalWrite(LED_STATUS, LOW);
  digitalWrite(TFT_BLK, HIGH);   

  SPI.begin();
  tft.init(135, 240); 
  tft.setRotation(1);

  // --- 1. MOSTRAR PANTALLA DE PRESENTACIÓN ---
  pantallaPresentacion();
  delay(4000); 

  // --- 2. INICIAR CONEXIONES ---
  conectarWiFi();
  
  if(WiFi.status() == WL_CONNECTED){
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  }

  mfrc522.PCD_Init();
  pantallaPrincipal();
}

void loop() {
  if (millis() - tiempoAnterior > 10000) {
    actualizarRelojEnPantalla();
    tiempoAnterior = millis();
  }

  if ( ! mfrc522.PICC_IsNewCardPresent()) return;
  if ( ! mfrc522.PICC_ReadCardSerial()) return;

  String idLeido = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
     idLeido.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
     idLeido.concat(String(mfrc522.uid.uidByte[i], HEX));
  }
  idLeido.toUpperCase();
  idLeido.trim();

  bool accesoConcedido = false;
  String nombreUsuario = "DESCONOCIDO";

  for (int i = 0; i < numUsuarios; i++) {
    if (idLeido == usuariosPermitidos[i].uid) {
      accesoConcedido = true;
      nombreUsuario = usuariosPermitidos[i].nombre;
      break; 
    }
  }

  if (accesoConcedido) {
    visualAccesoOK(nombreUsuario);
    enviarDatosPython(idLeido); // <-- ENVÍO AL SERVIDOR
  } else {
    visualAccesoDenegado();
  }

  mfrc522.PICC_HaltA();
  delay(2500); 
  pantallaPrincipal();
  actualizarRelojEnPantalla(); 
}

// ==========================================
//        FUNCIONES DE CONECTIVIDAD
// ==========================================

void enviarDatosPython(String uid) {
  if(WiFi.status() == WL_CONNECTED){
    HTTPClient http;
    http.begin(serverName);
    http.addHeader("Content-Type", "application/json");
    
    // Armar el paquete JSON
    String httpRequestData = "{\"rfid\":\"" + uid + "\"}";
    
    // Enviar por POST y leer respuesta
    int httpResponseCode = http.POST(httpRequestData);
    Serial.print("Enviado a Python. Codigo HTTP: ");
    Serial.println(httpResponseCode);
    
    http.end();
  } else {
    Serial.println("Error: WiFi desconectado, no se pudo enviar el registro.");
  }
}

void conectarWiFi() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setFont(&FreeSans9pt7b); 
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(15, 60); 
  tft.print("Conectando WiFi");
  
  WiFi.begin(ssid, password);
  
  int intentos = 0;
  while (WiFi.status() != WL_CONNECTED && intentos < 20) {
    delay(500);
    tft.print(".");
    intentos++;
  }
  tft.setFont(); 
}

String obtenerHora() {
  struct tm timeinfo;
  if(!getLocalTime(&timeinfo)){
    return "--:--";
  }
  char timeStringBuff[10];
  strftime(timeStringBuff, sizeof(timeStringBuff), "%H:%M", &timeinfo);
  return String(timeStringBuff);
}

// ==========================================
//           FUNCIONES DE INTERFAZ
// ==========================================

void pantallaPresentacion() {
  tft.fillScreen(ST77XX_BLACK);
  tft.drawRoundRect(2, 2, 236, 131, 5, ST77XX_CYAN);
  tft.setFont(&FreeSans9pt7b);
  
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(15, 30); 
  tft.print("SISTEMA DE CONTROL");

  tft.setCursor(35, 55); 
  tft.print("DE ASISTENCIAS");

  tft.setTextColor(ST77XX_YELLOW);
  tft.setCursor(30, 85); 
  tft.print("EMPRESA GUIMO");

  tft.setTextColor(ST77XX_CYAN);
  tft.setCursor(45, 115); 
  tft.print("AMBATO - 2026");

  tft.setFont(); 
}

void actualizarRelojEnPantalla() {
  tft.fillRect(180, 0, 60, 20, 0x01E9); 
  tft.setFont(); 
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(195, 6);
  tft.print(obtenerHora());
}

void dibujarBarraEstado(uint16_t colorFondo) {
  tft.fillRect(0, 0, 240, 20, colorFondo); 
  tft.setFont(); 
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(5, 6);
  tft.print("SISTEMA DE ACCESO");
}

void pantallaPrincipal() {
  tft.fillScreen(ST77XX_BLACK);
  dibujarBarraEstado(0x01E9); 
  
  tft.drawRoundRect(10, 30, 220, 95, 8, ST77XX_CYAN);
  
  tft.setFont(&FreeSansBold12pt7b); 
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1); 
  tft.setCursor(45, 75); 
  tft.println("ESPERANDO");
  tft.setCursor(65, 105);
  tft.println("TARJETA");
}

void visualAccesoOK(String usuario) {
  tft.fillScreen(ST77XX_GREEN);
  dibujarBarraEstado(ST77XX_BLACK); 
  
  tft.setFont(&FreeSansBold12pt7b);
  tft.setTextColor(ST77XX_BLACK);
  tft.setCursor(45, 65);
  tft.println("ACCESO OK");
  
  tft.setFont(&FreeSans9pt7b); 
  tft.setCursor(25, 105); 
  tft.println(usuario);
  
  digitalWrite(LED_STATUS, HIGH);
  delay(1500);
  digitalWrite(LED_STATUS, LOW);
}

void visualAccesoDenegado() {
  tft.fillScreen(ST77XX_RED);
  dibujarBarraEstado(ST77XX_BLACK);
  
  tft.setFont(&FreeSansBold12pt7b);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(75, 65);
  tft.println("ERROR");
  
  tft.setFont(&FreeSans9pt7b);
  tft.setCursor(30, 105);
  tft.println("TARJETA INVALIDA");
  
  for(int i=0; i<4; i++) {
    digitalWrite(LED_STATUS, HIGH); delay(100);
    digitalWrite(LED_STATUS, LOW); delay(100);
  }
}
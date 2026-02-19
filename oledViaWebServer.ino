#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <WebServer.h>

constexpr int SCREEN_WIDTH = 128;
constexpr int SCREEN_HEIGHT = 64;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const char* ssid = "NOME";
const char* password = "SENHA";

WebServer server(80);
String mensagemDisplay = "Aguardando...";
int n = 2;


// Página HTML que o ESP32 vai servir
void handleRoot() {
  String html = "<html><body>";
  html += "<h1>Controle do Display</h1>";
  html += "<form action='/setmsg'>Texto: <input type='text' name='texto'>";
  html += "<input type='number' name='valor'>";
  html += "<input type='submit' value='Enviar'></form>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

// Função que processa o texto enviado pelo formulário
void handleMessage() {
  if (server.hasArg("texto")) {
    mensagemDisplay = server.arg("texto"); // Captura o que foi digitado
  }

  if(server.hasArg("valor")){
    n = server.arg("valor").toInt();
  }
  server.send(200, "text/html", "<h1>Recebido!</h1><a href='/'>Voltar</a>");
}

void setup() {
  Serial.begin(115200);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for(;;);
  }
  display.clearDisplay();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  
  Serial.println("\nConectado! IP: ");
  Serial.println(WiFi.localIP()); // COPIE ESSE IP NO NAVEGADOR

  server.on("/", handleRoot);           // Página inicial
  server.on("/setmsg", handleMessage);  // Onde o texto é processado
  server.begin();
}

void loop() {
  server.handleClient(); // Mantém o servidor rodando
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.println("IP: " + WiFi.localIP().toString());
  display.println("---------------------");
  display.setCursor(0, 30);
  display.setTextSize(n);
  display.print(mensagemDisplay); // Exibe o texto do site!
  display.display();
}
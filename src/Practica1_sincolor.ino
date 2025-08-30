/******************************************
 *
 * This example works for both Industrial and STEM users.
 *
 * Developed by Jose Garcia, https://github.com/jotathebest/
 *
 * ****************************************/

/****************************************
 * Include Libraries
 ****************************************/
#include "UbidotsEsp32Mqtt.h"
#include "UbiConstants.h"
#include "UbiTypes.h"
#include <DHT.h>
#include <TFT_eSPI.h>

#define DHTPIN 27
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
TFT_eSPI tft = TFT_eSPI(); 


/****************************************
 * Define Constants
 ****************************************/
const char *UBIDOTS_TOKEN = "BBUS-UkzwtuzBxN30Phv4rvmweu6rghq4nU";   // Put here your Ubidots TOKEN
const char *WIFI_SSID = "Blanco";     // Put here your Wi-Fi SSID
const char *WIFI_PASS = "wanda123";      // Put here your Wi-Fi password
const char *DEVICE_LABEL = "esp32";   // Put here your Device label to which data  will be published
const char *VARIABLE_LABEL_TEMP = "Temperatura";
const char *VARIABLE_LABEL_HUM = "Humedad";

const int PUBLISH_FREQUENCY = 5000; // Update rate in milliseconds

unsigned long timer;
uint8_t analogPin = 27 ; // Pin used to read data from GPIO34 ADC_CH6.

Ubidots ubidots(UBIDOTS_TOKEN);

/****************************************
 * Auxiliar Functions
 ****************************************/

void callback(char *topic, byte *payload, unsigned int length)
{
  Serial.print("Message arrived [");
  
  Serial.print(topic);
  Serial.print("] ");
  for (int i = 0; i < length; i++)
  {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

/****************************************
 * Main Functions
 ****************************************/

void setup()
{
  Serial.begin(115200);
  ubidots.connectToWifi(WIFI_SSID, WIFI_PASS);
  ubidots.setCallback(callback);
  ubidots.setup();
  ubidots.reconnect();
  tft.init();
  //tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(0, 0);
  tft.println("Iniciando...");
  dht.begin();

  timer = millis(); // Inicializa el temporizador al inicio
}

void loop()
{
  // put your main code here, to run repeatedly:
  if (!ubidots.connected())
  {
    ubidots.reconnect();
  }

  // === MODIFICACIÓN CLAVE AQUÍ ===
  // Compara el tiempo actual con el temporizador y el intervalo de publicación
  // Esta forma maneja correctamente el desbordamiento de millis()
  if (millis() - timer > PUBLISH_FREQUENCY) // triggers the routine every 5 seconds
  {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)){
    Serial.println("Error!");
    return;
  }

  Serial.print(F("Humedad: "));
  Serial.print(h);
  Serial.print(F("% Temperatura: "));
  Serial.print(t);
  Serial.println(F("C"));

tft.fillScreen(TFT_BLACK);
tft.drawString("Hume -> " + String(h) + " %", 10, 40, 2);
tft.drawString("Temp -> " + String(t) + " °C", 10, 70, 2);




  ubidots.add(VARIABLE_LABEL_HUM, h); // Insert your variable Labels and the value to be sent
  ubidots.add(VARIABLE_LABEL_TEMP, t); // Insert your variable Labels and the value to be sent

  ubidots.publish(DEVICE_LABEL);
  timer = millis(); // Actualiza el temporizador para el siguiente intervalo
  }
  ubidots.loop();
}
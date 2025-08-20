// PROGRAMA PARA ENVIAR DATOS DE SENSORES A ADAFRUIT IO

// librerias
#include <WiFi.h>
#include "AdafruitIO_WiFi.h"

// conf wifi
const char* ssid = "***";         //POCOM3 //
const char* password = "***";  //123456789 //

// credenciales para ADAFRUIT IO
#define IO_USERNAME "Aquivaeluser" 
#define IO_KEY "****"

//pines para los sensores usar del 32 al 35 porque los otros se comportan de forma rara
const int pinElectricidad = 34;    
const int pinGas = 35; 
const int pinAgua = 33;
const int pinPresencia = 32;

//variables para guardar la lectura de los sensores
int iElectricidad;
int iGas;
int iAgua;
int iPresencia;

// Cliente Adafruit IO
AdafruitIO_WiFi io(IO_USERNAME, IO_KEY, ssid, password);

// Feeds
AdafruitIO_Feed *feedSonido = io.feed("Sonido");    // Para datos de decibeles
AdafruitIO_Feed *feedLiquido = io.feed("Liquido");  // Para porcentaje de líquido

void setup() {
  Serial.begin(115200);
  while(!Serial); // Espera solo en puerto serial para debug

  Serial.println("\nIniciando conexión...");
  
  // Conexión WiFi y Adafruit IO
  io.connect();
  
  // Esperar conexión
  while(io.status() < AIO_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nConectado a Adafruit IO!");
  Serial.println("Iniciando monitoreo de sensores...");
}

void loop() {
  // Mantener conexión activa
  io.run();

  // Lectura de sensores
  iLecturaSonido = analogRead(pinSonido);
  iLecturaLiquido = analogRead(pinLiquido); 
  
  // Procesamiento de datos
  fDecibeles = iLecturaSonido / 31.0;              // Conversión a decibeles
  iLiquido = map(iLecturaLiquido, 0, 4095, 0, 100); // Conversión a porcentaje
  
  // Mostrar datos por serial
  Serial.print("Sonido: ");
  Serial.print(fDecibeles);
  Serial.print(" dB | Liquido: ");
  Serial.print(iLiquido);
  Serial.println("%");

  // Enviar datos a Adafruit IO
  feedSonido->save(fDecibeles);
  feedLiquido->save(iLiquido);
  
  Serial.println("Datos enviados a Adafruit IO");
  
  delay(20000); // Espera 20 segundos entre envíos
}

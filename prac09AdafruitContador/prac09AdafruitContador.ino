//PROGRAMA DE CONEXIÓN A ADAFRUIT IO POR WIFI

//VARIABLES DE ENTORNO
//Biblioteca para conexión inalámbrica por Wifi
#include <WiFi.h>
//Biblioteca para conexión con Adafruit IO
#include "AdafruitIO_WiFi.h"

//VARIABLES DE ENTORNO
//Credenciales de red Wifi
const char* ssid="***"; //POCOM3  //
const char* password="***";  //123456789  //

// Configura tus credenciales de Adafruit IO
#define IO_USERNAME "****"
#define IO_KEY "*****"

// Inicializa el cliente de Adafruit IO
AdafruitIO_WiFi clienteIO(IO_USERNAME, IO_KEY, ssid, password);

// Define el feed
AdafruitIO_Feed *FeedLedContador = clienteIO.feed("IOT");

//Led indicador
int iPinLed=23;

void setup() 
{
  pinMode(iPinLed,OUTPUT);
  Serial.begin(9600);
  delay(1000);

  //Inicializando conexión Wifi con ssid y el password de la red
  Serial.println("Inicializando conexion con Wifi");
  clienteIO.connect();

  //Inicializando el evento de callback para la llegada de mensajes del feed
  FeedLedContador->onMessage(MensajeRecibido);
  
  Serial.println("Conectando a: "+String(ssid));
  while(clienteIO.status() < AIO_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println(".");
  Serial.println("Conexion a "+String(ssid)+" exitosa");
}

void loop() 
{
  //Contador
  for(int iContador=0;iContador<=10;iContador++)
  {Serial.println("Enviando: "+String(iContador));
    //Enviar contador a Adafruit
    FeedLedContador->save(iContador);
    delay(1000);
    //Keep alive de conexión a Adafruit IO
    clienteIO.run();
    delay(20000);
  }
}

//Función de evento de callback para recibir mensajes del feed
void MensajeRecibido(AdafruitIO_Data *data)
{
  Serial.print("Recibido: ");
  String sRecibido = data->value();
  Serial.println(sRecibido);

  //Control del LED según el valor del mensaje recibido
  if(sRecibido=="Encendido")
  {
    digitalWrite(iPinLed, HIGH);
    Serial.println("Led encendido");
  }
  else if(sRecibido=="Apagado")
  {
    digitalWrite(iPinLed, LOW);
    Serial.println("Led apagado");
  }
}

#include <WiFi.h>
#include <ThingSpeak.h>
//Variables de entorno
const char* ssid="POCOM3";
const char* password="123456789";
unsigned long IdCanal=2913249;
const char* APIKey="*****"; // aqui va la API KEY

//cliente wifi
WiFiClient Cliente;

void setup() {
  Serial.begin(9600);
  Serial.println('Iniciando...');
  WiFi.begin(ssid,password);  
  while(WiFi.status() != WL_CONNECTED){
      delay(500);
  Serial.print(".");
  }
  Serial.println("Conectado a: "+String(ssid));
  ThingSpeak.begin(Cliente);
  delay(5000);
}

void loop() {
  for(int iContador=0;iContador<=10;iContador++){
    Serial.println("Enviando contador a thingspeak: "+String(iContador));
    ThingSpeak.setField(1,iContador);
    ThingSpeak.writeFields(IdCanal,APIKey);
    Serial.println("Valor enviado a ThingSpeak");
    delay(19500);
  }
}

#include <WiFi.h>
#include <ThingSpeak.h>
//Variables de entorno
const char* ssid="POCOM3";
const char* password="123456789";
unsigned long IdCanal=2913249;
const char* APIKey="*****";
int pinPWM = 34;
float fVoltaje;
int iAngulo;
int iLectura_ADC;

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
    iLectura_ADC = analogRead(pinPWM);
    fVoltaje = 0.0012207 * iLectura_ADC;
    iAngulo = map(iLectura_ADC,0,4096,0,270);
    Serial.println("Enviando datos a thingspeak: "+ String(fVoltaje)+" y "+String(iAngulo));
    Serial.println(iLectura_ADC);
    Serial.println(fVoltaje);
    ThingSpeak.setField(1,fVoltaje);
    ThingSpeak.setField(2,iAngulo);
    ThingSpeak.writeFields(IdCanal,APIKey);
    //ThingSpeak.writeFields(IdCanal,APIKey);
    Serial.println("Valor enviado a ThingSpeak");
    delay(19500);
  
}

#include <WiFi.h>
#include <ThingSpeak.h>
//Variables de entorno
const char* ssid="POCOM3"; //POCOM3  //INFINITUM***
const char* password="123456789"; //123456789  //****
unsigned long IdCanal=2913249;
const char* APIKey="*****";
int pinPWM = 34;
int pinPWM2 = 35;
float fDecibeles;
int iLiquido;
int iLectura_ADC;
int iLectura_ADC2;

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
  Serial.println("Conectado a: "+ String(ssid));
  ThingSpeak.begin(Cliente);
  delay(5000);
}

void loop() {
    iLectura_ADC = analogRead(pinPWM);
    iLectura_ADC2 = analogRead(pinPWM2); 
    fDecibeles = iLectura_ADC / 31.0;
    iLiquido = map(iLectura_ADC2,0,4095,0,100);
    Serial.println("Enviando datos a thingspeak: "+ String(fDecibeles)+" y "+String(iLiquido));
    Serial.println("Lectura local cruda " + String(iLectura_ADC) + " y " + String(iLectura_ADC2));
    Serial.println(String(fDecibeles) + " decibeles y " + String(iLiquido) + " porciento");
    ThingSpeak.setField(1,fDecibeles);
    ThingSpeak.setField(2,iLiquido);
    ThingSpeak.writeFields(IdCanal,APIKey);
    Serial.println("Valor enviado a ThingSpeak");
    delay(19500);
  
}

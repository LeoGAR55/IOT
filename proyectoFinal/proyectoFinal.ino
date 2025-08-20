// PROYECTO FINAL IOT 
// emulacion de medidor IOT

// librerias
#include <WiFi.h>
#include "AdafruitIO_WiFi.h"

// conf wifi
const char* ssid = "POCOM3";         //POCOM3 // INFINITUM***
const char* password = "123456789";  //123456789 //****

// credenciales para ADAFRUIT IO
#define IO_USERNAME "AquiVaELUSUARIO" 
#define IO_KEY "AquiValacontraseña"

//pines para los sensores usar del 32 al 35 porque los otros se comportan de forma rara
const uint8_t pinElectricidad = 34;    // uint8 va de 0 a 255
const uint8_t pinGas = 35; 
const uint8_t pinAgua = 33;
const uint8_t pinPresencia = 32;

// pines para los actuadores
const uint8_t pinR=23;
const uint8_t pinG=22; // led rgb 1 para electricidad
const uint8_t pinB=21;
const uint8_t pinLed=19; // pin para presencia
const uint8_t pinBuzzer=16;
const uint8_t btnEmergencia=17; // boton d eparo
// pines para el l293d
//const uint8_t pinEn=25;
const uint8_t pinIn1=26;
const uint8_t pinIn2=27;

// variables para guardar el estado persistente del motor
bool cerrarLlave = false;
bool abrirLlave = false;

//variables para guardar la lectura de los sensores
uint16_t iElectricidad; // las lecturas nunca pasan de 4096, usamos uint16_t para optimizar almacenamiento
uint16_t iGas;
uint16_t iAgua;
bool bPresencia;

// variables para convertir las lecturas de los sensores a valores del mundo real
float fKwh; // electricidad
float fMetrosCubicos; // gas
float fLitros; // agua

// variables para guardar el acumulado de las lecturas de los sensores en valores del mundo real
// para luego tomar desiciones conforme a este acumulado
float litrosAcumulados = 0;
float kwhAcumulados = 0;
float metrosCubicosAcumulados = 0;

// variables para manejar el tiempo
//unsigned long tiempoPrograma; // aqui vamos a asignar la func milis(), en realidad esta variable puede no existir peor la pongo para mas claridad,
                           // milis regresa la cantidad de segundos desde que se inicio el programa
unsigned long ultimoEnvio; // periodo de tiempo desde el ultimo envio
const unsigned long periodoTiempo = 20000; // periodo de tiempo entre envios a adfaruit
unsigned long ultimaCaptura = 0; // variable para restar y comparar con milis(), igual que ultimoEnvio
const unsigned long periodoSegundos4 = 4000; //4seg, voy a usar la misma variable para el tiempo de prendido en el motor y el print serial
unsigned long ultimaActivacion = 0; // ultima activacion del motor, toma el valor de milis() y lo compara al prox milis() dentro de 4s

// Cliente Adafruit IO
AdafruitIO_WiFi io(IO_USERNAME, IO_KEY, ssid, password);

// feeds para guardar las mediciones con valores del "mundo real"
AdafruitIO_Feed *feedAgua = io.feed("Agua");    // para el sens de agua
AdafruitIO_Feed *feedGas = io.feed("Gas");  // gas
AdafruitIO_Feed *feedElectricidad = io.feed("Electricidad"); // electricidad
AdafruitIO_Feed *feedPresencia = io.feed("Presencia");// presencia

// feeds para mandar el acumulado y actuar si supera el umbral establecido en adafruitIO
AdafruitIO_Feed *feedacumuladoAgua = io.feed("acumuladoAgua");
AdafruitIO_Feed *feedacumuladoGas = io.feed("acumuladoGas");
AdafruitIO_Feed *feedacumuladoElectricidad = io.feed("acumuladoElectricidad");

// feeds para resetear los acumulados
AdafruitIO_Feed *feedresetearAgua = io.feed("resetearAgua");
AdafruitIO_Feed *feedresetearElectricidad = io.feed("resetearElectricidad");
AdafruitIO_Feed *feedresetearGas = io.feed("resetearGas");

void setup() {
  // configuracion pines
  pinMode(btnEmergencia,INPUT_PULLDOWN);
  pinMode(pinPresencia, INPUT); // pin digital tipo input para el sensor de presencia
  pinMode(pinR, OUTPUT);
  pinMode(pinG, OUTPUT);
  pinMode(pinB, OUTPUT);
  pinMode(pinLed, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);
  //pinMode(pinEn, OUTPUT); // lo mande directo a vcc
  pinMode(pinIn1, OUTPUT);
  pinMode(pinIn2, OUTPUT);
  //digitalWrite(pinEn, HIGH); // setear enable a 1 

  Serial.begin(9600);
  Serial.println("\nIniciando conexión...");
  
  // Conexión WiFi y Adafruit IO
  io.connect();

  // iniciando eventos callback para recibir mensajes del feed
  // mensajes para manejar los actuadores
  feedacumuladoAgua->onMessage(MensajeAgua);
  feedacumuladoElectricidad->onMessage(MensajeElectricidad);
  feedacumuladoGas->onMessage(MensajeGas);
  feedPresencia->onMessage(MensajePresencia);
  
  // Esperar conexión
  while(io.status() < AIO_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  //tiempoPrograma = millis();
  Serial.println("\nConectado a Adafruit IO!");
  Serial.println("Iniciando monitoreo de sensores...");
} 

void loop() {
  // Mantener conexión activa
  io.run();
  if(digitalRead(btnEmergencia)==1){ // si el boton de emergencia es presionado (0 default)
    Serial.println("Boton de emergencia activado");    
    delay(5000); 
  }else{
    // lectura de los sensores
    iElectricidad = analogRead(pinElectricidad);
    iAgua = analogRead(pinAgua);
    iGas = analogRead(pinGas);
    bPresencia = digitalRead(pinPresencia);
    
    // procesamiento de datos
    fKwh = iElectricidad * 0.000244;  // consumo promedio en mexico es de +-10 kwh a diario entonces 4095 = 1kwh para este ejemplo valores 0 a 1
    fMetrosCubicos = iGas * 0.00053; // tomando como referencia un consumo promedio de 2.2 m3 diarios 4095= 2.2m3 valores: 0 a 2.2 (2.2 /4095)
    fLitros = iAgua * 0.1660; // como promdio de 680 l de agua diarios valores 0 a 680 (680 /4095)
    // 1 metro cubico de agua = 1000 litros
    
    // bloque de debugs en serial
    if (millis() - ultimaCaptura >= periodoSegundos4) { // imprimimos cada 4 seg
      ultimaCaptura = millis(); // setear contador
      Serial.printf("Sensores crudos: E=%d A=%d G=%d P=%d\n", iElectricidad, iAgua, iGas, bPresencia); // datos crudos
      Serial.printf("Sensores procesados: E=%.2f A=%.2f G=%.2f\n", fKwh, fMetrosCubicos, fLitros); //datos procesados
      Serial.printf("Acumulados: Agua=%.2fL, Gas=%.2fm3, Electricidad=%.2fkWh\n",litrosAcumulados, metrosCubicosAcumulados, kwhAcumulados); // acumulados
  
        // sumatoria de acumulados
    litrosAcumulados += fLitros;
    kwhAcumulados += fKwh;
    metrosCubicosAcumulados += fMetrosCubicos;
    }
    
    // enviando datos a ADAFRUITIO cada 20 segundos
    if( millis() - ultimoEnvio >= periodoTiempo){ // si la diferencia entre tiempoProg y ultimo envio es de 20 entonces
      ultimoEnvio = millis();               // reiniciamos el contador de ultimo envio para esperar que la dif vuelva a ser de 20 seg
      // envio de datos cada 20 seg
      Serial.println("----INICIO ENVIO DE DATOS-----");
      // lecturas normales
      feedElectricidad->save(fKwh);
      feedAgua->save(fLitros);
      feedGas->save(fMetrosCubicos);
      feedPresencia->save(bPresencia);
      // acumulados
      feedacumuladoAgua->save(litrosAcumulados);
      feedacumuladoElectricidad ->save(kwhAcumulados);
      feedacumuladoGas->save(metrosCubicosAcumulados);   
      Serial.println("-----------DATOS ENVIADOS A ADAFRUIT-----------");
    }
    // manejo de la llave (motor) a traves de las variables booleanas globales de cerrar y abrir
    // estas variables las actualizamos en mensajeAgua y aqui para mantener el estado
    if (cerrarLlave) { // si cerrar llave es true prendemos el motor
      digitalWrite(pinIn1, HIGH);
      digitalWrite(pinIn2, LOW);
      if (millis() - ultimaActivacion >= periodoSegundos4) { // y cuando hayan pasado 4seg lo apagamos 
        digitalWrite(pinIn1, LOW);
        digitalWrite(pinIn2, LOW);
        cerrarLlave = false;  // seteamos la var global al estado actual
        Serial.println("OOOOO Motor apagado tras cerrar llave ooooo");
      }
    }
    else if (abrirLlave) {
      digitalWrite(pinIn1, LOW);
      digitalWrite(pinIn2, HIGH);
      if (millis() - ultimaActivacion >= periodoSegundos4) {
        digitalWrite(pinIn1, LOW);
        digitalWrite(pinIn2, LOW);
        abrirLlave = false;
        Serial.println("OOOOO Motor apagado tras abrir llave ooooo");
      }
    }  
    delay(10);
  }
}
// ---- funciones para manejar eventos callback
void MensajeElectricidad(AdafruitIO_Data *data){ // 6 ok 8 medio 10 rojo
  Serial.print("Recibido electricidad: ");
  String sRecibido = data->value();
  Serial.println(sRecibido);

  //Control del LED según el valor del mensaje recibido
  if(sRecibido=="Verde")
  {
    digitalWrite(pinG, HIGH);
    digitalWrite(pinR, LOW);
    digitalWrite(pinB, LOW);
    Serial.println("Consumo elec ok: menor a 6 kwh");
  }
  else if(sRecibido=="Amarillo")
  {
    digitalWrite(pinR, LOW);
    digitalWrite(pinG, LOW);
    digitalWrite(pinB, HIGH);
    Serial.println("Consumo elec promedio: mayor a 6 pero menor a 10kwh");
  }else if (sRecibido=="Rojo")
  {
    digitalWrite(pinR,HIGH);
    digitalWrite(pinG, LOW);
    digitalWrite(pinB, LOW);
    Serial.println("Consumo elec sobrepasado: mayor a 10kwh");
  }else if (sRecibido == "1"){
    kwhAcumulados = 0; // si se recibe 1 reiniciamos los kwh acumulados
    Serial.println("************* Kwh acumulados reiniciados ***********");
  }
}  

void MensajeAgua(AdafruitIO_Data *data){ // 680 cerrar llave
  Serial.print("Recibido agua: ");
  String sRecibido = data->value();
  Serial.println(sRecibido);

  if(sRecibido=="Cerrar")
  {
    cerrarLlave = true; // actualizar las variables que mantienen el edo global del motor para ejecutar el bloque de codigo en el loop
    abrirLlave = false;
    ultimaActivacion = millis();
    Serial.println("OOOOOOOOOOOOOOOO Cerrando llave oooooooooooooo");
  }
  else if (sRecibido == "1"){ // si se recibe 1 del momentary button del dashboard
    abrirLlave = true;
    cerrarLlave = false;
    ultimaActivacion = millis();
    Serial.println("OOOOOOOOOOOOOOOOOOOOO Abriendo llave oooooooooooooooooooo");
    litrosAcumulados = 0;
  }
}  

void MensajeGas(AdafruitIO_Data *data){ // 2.2 m3 promedio diario
  Serial.print("Recibido gas: ");
  String sRecibido = data->value();
  Serial.println(sRecibido);

  //Control del LED según el valor del mensaje recibido
  if(sRecibido=="Verde")
  {
    Serial.println("Consumo gas ok: menor a 1.6 metros cubicos");
  }
  else if(sRecibido=="Amarillo")
  {
    Serial.println("Consumo gas promedio: mayor a 1.6 pero menor a 2.2 metros cubicos");
  }else if (sRecibido=="Rojo")
  {
    digitalWrite(pinBuzzer,HIGH);
    Serial.println("Consumo gas sobrepasado: mayor a 2.2 metros cubicos");
  }else if (sRecibido == "1"){
    metrosCubicosAcumulados = 0; // si se recibe 1 reiniciamos los m3 acumulados
    digitalWrite(pinBuzzer,LOW);
    Serial.println("************* Metros cubicos acumulados reiniciados ***********");
  }
} 

void MensajePresencia(AdafruitIO_Data *data)
{
  Serial.print("Recibido presencia: ");
  String sRecibido = data->value();
  Serial.println(sRecibido);

  //Control del LED según el valor del mensaje recibido
  if(sRecibido=="Encendido")
  {
    digitalWrite(pinLed, HIGH);
    Serial.println("Led encendido");
  }
  else if(sRecibido=="Apagado")
  {
    digitalWrite(pinLed, LOW);
    Serial.println("Led apagado");
  }
}

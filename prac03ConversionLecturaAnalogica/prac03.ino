//Lectura ADC

//Variables
int iLectura_ADC;
float iGrados;
int salida;
//Configuracion

void setup() {
  Serial.begin(9600);
  Serial.print("Hola ");  
}

void loop() {
  iLectura_ADC = analogRead(36); //lectura de entrada analogica
  iGrados = (270 * iLectura_ADC)/4096;
  //Serial.print("Lectura ADC: ");
  //Serial.println(iLectura_ADC);//impresion de ADC
  Serial.print("Grados en regla de 3: ");
  Serial.println(iGrados);
  salida=map(iLectura_ADC,0,4096,0,270);
  Serial.print("Grados en map: ");
  Serial.println(salida);
  delay(10);
}

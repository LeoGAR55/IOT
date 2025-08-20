//Vari  3 23ables
int iLectura_ADC;
int iPorcentaje;
int iLectura_PWM;

const int pines[] = {13}; // pines para los leds
//Configuracion

void setup() {
  Serial.begin(9600);
  Serial.print("Hola mundo, esta es la practica 4");  
  for (int i = 0; i < 1 ; i++) {
    pinMode(pines[i], OUTPUT); //asignando el arreglo de leds como salidas
  }
}

void loop() {
  iLectura_ADC = analogRead(36); //lectura de entrada analogica 
  iPorcentaje = map(iLectura_ADC,0,4096,0,100); //calculamos el porcentaje
  iLectura_PWM = map(iLectura_ADC,0,4096,0,256); //conversion de 4096 a 256
//encendemos leds
  analogWrite(13,iLectura_ADC);

  Serial.print("lectura cruda del sensor: ");
  Serial.print(iLectura_ADC);
  Serial.print(" porcentaje: ");
  Serial.print(iPorcentaje);
  Serial.print(" pwm: ");
  Serial.print(iLectura_PWM);
  Serial.println(" ");
  delay(100);
}

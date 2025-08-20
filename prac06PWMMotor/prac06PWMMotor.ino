//Vari  3 23ables
int iLectura_ADC;
int iPorcentaje;
int iLectura_PWM;
int pinPWM = 13; // mandar al enable 
int pinBtnEmergencia = 32;
//Configuracion

void setup() {
  Serial.begin(9600);
  Serial.print("Hola mundo, esta es la practica 6");  
  pinMode(pinPWM, OUTPUT); //asignando pin 13 como salida del pwm
  pinMode(32, INPUT_PULLDOWN); //btn con resistencia pull-up
}
void loop() {
  if(digitalRead(pinBtnEmergencia)==1){ // si el boton de emergencia es presionado (0 default)
    Serial.println("Boton de emergencia activado"); 
    analogWrite(pinPWM,0);   
    delay(5000); //paramos motor
    
  }else{

  iLectura_ADC = analogRead(12); //lectura de entrada analogica 
  iPorcentaje = map(iLectura_ADC,0,4096,0,100); //calculamos el porcentaje
  iLectura_PWM = map(iLectura_ADC,0,4096,0,255); //conversion de 4096 a 255
  analogWrite(pinPWM,iLectura_PWM); //mandamos la señal del pwm al enable del l293d

  }
  Serial.print("lectura cruda del sensor: ");
  Serial.print(iLectura_ADC);
  Serial.print(" duty cycle: ");
  Serial.print(iPorcentaje);
  Serial.print(" pwm: ");
  Serial.print(iLectura_PWM);
  Serial.println(" ");
  delay(100);

}

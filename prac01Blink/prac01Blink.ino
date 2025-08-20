/*
Este programa va a encender el LED por una frecuencia definida por el usuario
*/

// the setup function runs once when you press reset or power the board
void setup() {
  // initialize digital pin LED_BUILTIN as an output.
  int iPinSalida = 5;
  int iPinEntrada= 18;
  pinMode(iPinSalida, OUTPUT); //pin a configurar y su modo (entrada y salida)
  pinMode(iPinEntrada, INPUT);
}

// the loop function runs over and over again forever
void loop() {
  int iValor = digitalRead(18);
  if( iValor == HIGH){
    digitalWrite(5, LOW);    // turn the LED off by making the voltage LOW
  } else{
    digitalWrite(5, HIGH);   // turn the LED on (HIGH is the voltage level) 
  }
}

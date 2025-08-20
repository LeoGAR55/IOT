/*
int iBoton1 = 34; // pines para los botones
int iBoton2 = 35 ;  
int iBoton3= 32; 
int iBoton4 = 33; 
int iBoton5 = 25; 
*/
const int iBotones[] = {22, 21, 19, 18, 5}; // pines para los push buttons
const int iLed = 23; // pin para el led 

const int iCodigo[] = {1, 2, 3}; // array para el codigo de la cerradura
int iTemporal[3] = {0}; // array para guardar la comb del usuario
int indice = 0; //indice para iTemporal

void setup() {
  // configuracion de los pines
  /*
  pinMode(iBoton1, INPUT);
  pinMode(iBoton2, INPUT);
  pinMode(iBoton3, INPUT);
  pinMode(iBoton4, INPUT);
  pinMode(iBoton5, INPUT);
  */
  Serial.begin(9600); // para debugear
  Serial.println("inicio");

  for (int i = 0; i < 5; i++) {
    pinMode(iBotones[i], INPUT);
  }
  pinMode(iLed, OUTPUT);
}

void loop() {
   /*
    if (digitalRead(iBoton1) == HIGH) { 
    guardarPresionado(1);
  } else if (digitalRead(iBoton2) == HIGH) { 
    guardarPresionado(2);
  } else if (digitalRead(iBoton3) == HIGH) { 
    guardarPresionado(3);
  } else if (digitalRead(iBoton4) == HIGH) { 
    guardarPresionado(4);
  } else if (digitalRead(iBoton5) == HIGH) { 
    guardarPresionado(5);
  }
  */
  // si un boton es presionado lo agregamos al array mediante una funcion
  for (int i = 0; i < 5; i++) {
    if (digitalRead(iBotones[i]) == HIGH) {
      Serial.print("Botón presionado: ");
      Serial.println(i +1 );
      guardarPresionado(i+1);
      delay(400); 
    }
  }
}
//metodo para agregar el boton presionado al array itemporal
void guardarPresionado(int button) {
  if (indice < 3) {
    iTemporal[indice] = button;// enviar al arreglo usando indice 
    indice++;
    if (indice == 3) { // si se ingresaron 3 numeros hacemos la comparacion
      comparar();
    }
  }
}

// metodo para comparar iTemporal con iCodigo
void comparar() {
  Serial.print("codigo a comparar: ");
  for (int i = 0; i < 3; i++) {
    Serial.print(iTemporal[i]);
  }
  Serial.println();
  bool correcto = true;
  for (int i = 0; i < 3; i++) {
    if (iTemporal[i] != iCodigo[i]) {
      correcto = false;
      break;
    }
  }

  if (correcto) {
    Serial.println("ok");
    digitalWrite(iLed, HIGH);
    delay(1000);
    digitalWrite(iLed, LOW);
  } else {
    Serial.println("incorrecto");
  }

 // seteamos todo el indice y el array a 0s para volver a usarlo
  memset(iTemporal, 0, sizeof(iTemporal));
  indice = 0;
  Serial.println("reinicio");
}

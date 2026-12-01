#include <Servo.h>

Servo esc;
int potPin = A0;
int valorPot;
int velocidad;

void setup() {
  esc.attach(9);
  Serial.begin(9600);

  // Armar ESC
  Serial.println("Armando ESC...");
  esc.writeMicroseconds(0);  // Señal mínima
  delay(3000);
  Serial.println("Listo!");
}

void loop() {
  valorPot = analogRead(potPin);                  
  velocidad = map(valorPot, 0, 1023, 1000, 2000);  
  esc.writeMicroseconds(velocidad);                

  Serial.print("Pot: "); 
  Serial.print(valorPot);
  Serial.print("  ->  Señal ESC: ");
  Serial.println(velocidad);

  delay(50);
}


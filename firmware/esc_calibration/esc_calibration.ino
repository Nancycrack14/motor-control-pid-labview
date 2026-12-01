#include <Servo.h>
Servo esc;

void setup() {
  esc.attach(9);
  Serial.begin(9600);
  Serial.println("Calibrando ESC...");
  
 
  esc.writeMicroseconds(2000);
  Serial.println("Conecta la batería ahora y espera los pitidos...");
  delay(5000);  // espera los pitidos del ESC

  
  esc.writeMicroseconds(1000);
  Serial.println("Bajando a mínimo...");
  delay(5000);

  Serial.println("Calibración terminada");
}

void loop() {
  // nada: solo se calibra una vez en setup()
}

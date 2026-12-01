#include <Servo.h>  // Para controlar el ESC

// qEncoder 
volatile long contador = 0;
const int pinA = 2;
const int pinB = 3;
const int PPR = 100;  // Pulsos por revolución
float rpm = 0.0;

// --- Potenciómetro y ESC ---
const int potPin = A0;
const int escPin = 9;
Servo esc;
int potValue = 0;
int signal = 1000; 

// --- Tiempo ---
unsigned long tPrevio = 0;

void setup() {
  Serial.begin(9600);

  // Encoder
  pinMode(pinA, INPUT_PULLUP);
  pinMode(pinB, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(pinA), contarPulsos, RISING);

  // ESC
  esc.attach(escPin);
  esc.writeMicroseconds(1000); // velocidad mínima
  delay(2000); // calibración ESC
}

void loop() {
  // --- Leer potenciómetro ---
  potValue = analogRead(potPin);  // 0–1023
  // Mapear a señal de 1000–2000 µs para ESC
  signal = map(potValue, 0, 1023, 1000, 2000);
  esc.writeMicroseconds(signal);

  // --- Calcular RPM cada segundo ---
  if (millis() - tPrevio >= 1000) {
    rpm = (contador / 400.0) * 60.0; // cuadratura = 4x
    Serial.print("PWM (us): ");
    Serial.print(signal);
    Serial.print(" | RPM: ");
    Serial.println(rpm, 1);

    contador = 0;
    tPrevio = millis();
  }
}

void contarPulsos() {
  if (digitalRead(pinB) == HIGH)
    contador++;
  else
    contador--;
}

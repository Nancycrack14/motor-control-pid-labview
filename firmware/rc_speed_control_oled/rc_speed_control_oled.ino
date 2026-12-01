#include <Servo.h>  
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// pantallita 
#define ANCHO 128
#define ALTO 64
Adafruit_SSD1306 oled(ANCHO, ALTO, &Wire, -1);

// Encoder 
volatile long contador = 0;
const int pinA = 2;
const int pinB = 3;
const int PPR = 100;
float rpm = 0.0;

// ESC y Control RC
const int escPin = 9;
const int chPin = 5;
Servo esc;
unsigned long pulso = 1500;

//  Calibración RC 
const int PULSO_MIN = 1100;
const int PULSO_NEUTRO = 1500;
const int PULSO_MAX = 1900;
const int DEADZONE = 25;

// --- Tiempo ---
unsigned long tPrevio = 0;

void setup() {
  Serial.begin(9600);

  // --- OLED ---
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C); 
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 0);
  oled.println("Iniciando...");
  oled.display();

  // Encoder 
  pinMode(pinA, INPUT);
  pinMode(pinB, INPUT);
  attachInterrupt(digitalPinToInterrupt(pinA), contarPulsos, RISING);

  // --- ESC ---
  esc.attach(escPin);
  esc.writeMicroseconds(PULSO_NEUTRO);
  delay(2000);

  oled.clearDisplay();
  oled.setCursor(0, 0);
  oled.println("Sistema listo");
  oled.display();
}

void loop() {
  // --- Leer el receptor RC ---
  pulso = pulseIn(chPin, HIGH, 25000);

  int signal;

  if (pulso >= PULSO_MIN && pulso <= PULSO_MAX) {

    if (abs(pulso - PULSO_NEUTRO) < DEADZONE) {
      signal = PULSO_NEUTRO;
    }
    else if (pulso > (PULSO_NEUTRO + DEADZONE)) {
      signal = map(pulso, PULSO_NEUTRO + DEADZONE, PULSO_MAX, 1550, 2000);
    }
    else {
      signal = map(pulso, PULSO_MIN, PULSO_NEUTRO - DEADZONE, 1000, 1450);
    }

    esc.writeMicroseconds(signal);
  }

  // --- Calcular RPM cada segundo ---
  if (millis() - tPrevio >= 1000) {

    rpm = (contador / (PPR * 4.0)) * 60.0;

    // --- Mostrar en OLED ---
    oled.clearDisplay();

    oled.setTextSize(2);
    oled.setCursor(0, 0);
    oled.print("RPM:");

    oled.setTextSize(3);
    oled.setCursor(0, 25);
    oled.print((int)rpm);

    oled.display();

    // --- Debug en Serial ---
    Serial.print("RC: ");
    Serial.print(pulso);
    Serial.print(" | ESC: ");
    Serial.print(signal);
    Serial.print(" | RPM: ");
    Serial.println(rpm);

    contador = 0;
    tPrevio = millis();
  }
}

// --- Interrupción del encoder ---
void contarPulsos() {
  if (digitalRead(pinB) == HIGH)
    contador++;
  else
    contador--;
}


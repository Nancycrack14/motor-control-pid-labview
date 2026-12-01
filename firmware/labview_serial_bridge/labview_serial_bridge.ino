#include <avr/interrupt.h>
#include <avr/io.h>

#define PWM 5

const int analogInput0 = A0;
int sensorValue = 0;
byte bsensorValue = 0;
byte duty_cycle = 0;
float temp = 0; 
byte incomingByte = 0;
float manipulation = 0;

void setup() {
Serial.begin(9600);  // opens serial port, sets data rate to 9600 bps
pinMode(PWM, OUTPUT);
}

void loop() {


 if (Serial.available() > 0) {
    // read the incoming byte:
    incomingByte = Serial.read();
                if (incomingByte == 255)
                { 
                sensorValue = analogRead(analogInput0);    
                  Serial.write((sensorValue >> 8) & 0xFF); // Send the upper byte first
                  Serial.write((sensorValue & 0xFF)); // Send the lower byte
                }
                else 
                 {
                   duty_cycle = incomingByte;
                   analogWrite(PWM, duty_cycle);
                 }
                Serial.flush();
  }


}

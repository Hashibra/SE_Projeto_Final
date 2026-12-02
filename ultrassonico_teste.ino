#include <NewPing.h>

#define TRIG_PIN 9
#define ECHO_PIN 10
#define MAX_DISTANCE 200

NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE);

void setup() {
  Serial.begin(9600);
}

void loop() {
  delay(50);

  int distancia = sonar.ping_cm();

  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");
}

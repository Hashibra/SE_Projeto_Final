const int sensor_infra = 13

void setup() {
  Serial.begin(9600);
  pinMode(sensor_infra, INPUT);
}

void loop() {
  int read = digitalRead(sensor_infra);
  Serial.print("Estado: ")
  Serial.println(read);
}

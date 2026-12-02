const int potPin = A5;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int valorBruto = analogRead(potPin);
  
  int percentual = map(valorBruto, 0, 1023, 0, 100);

  Serial.print("ADC: ");
  Serial.print(valorBruto);
  Serial.print(" | Porcentagem convertida: ");
  Serial.print(percentual);
  Serial.println("%");

  delay(200);
}

const int pot = A5;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int valorBruto = analogRead(pot);
  
  int valor255 = map(valorBruto, 0, 1023, 0, 255);

  int porcentagem = map(valor255, 0, 255, 0, 100);

  Serial.print("ADC: ");
  Serial.print(valorBruto);
  Serial.print(" | 0-255: ");
  Serial.print(valor255);
  Serial.print(" | Porcentagem: ");
  Serial.print(porcentagem);
  Serial.println("%");

  delay(200);
}

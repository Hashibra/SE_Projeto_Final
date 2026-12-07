const unsigned long t_calculo = 4000;
const unsigned long t_final = 8000;

unsigned long limite = 8000;

void setup() {
    Serial.begin(9600);
    Serial2.begin(9600);

    while (Serial2.available()) Serial2.read();

    Serial.println("Preparando jogo...");
    Serial2.write('I');
    delay(1000);

    if (Serial2.available()) {
        unsigned char segundos = Serial2.read();
        limite = (unsigned long)segundos * 1000;
        Serial.print("Dificuldade escolhida: ");
        Serial.print(segundos);
        Serial.println("s");
    }

    delay(4000);

    Serial.println("Calculando resultado...");
    Serial2.write('C');
    delay(t_calculo);

    Serial2.write('F');
    Serial2.write((unsigned char)0);
    delay(t_final);
}

void loop() {}

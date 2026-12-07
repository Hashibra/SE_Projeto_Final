const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
const int led4 = 11;

const unsigned long t_resultado = 4000;
const unsigned long t_calculo = 4000;
const unsigned long t_final = 8000;

const int led_desafio[4] = {led1, led2, led3, led4};
int posicao = 3;
unsigned char acertos = 0;
unsigned long limite = 10000;

void setup() {
    Serial.begin(9600);
    Serial2.begin(9600);
    Serial2.setTimeout(100);

    pinMode(led1, OUTPUT);
    pinMode(led2, OUTPUT);
    pinMode(led3, OUTPUT);
    pinMode(led4, OUTPUT);

    randomSeed(analogRead(A1));

    acertos = 0;
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
    digitalWrite(led3, LOW);
    digitalWrite(led4, LOW);

    while (Serial2.available()) Serial2.read();

    Serial.println("Preparando jogo...");
    Serial2.write('I');
    delay(5000);
    while (Serial2.available()) Serial2.read();

    posicao = 3;
    desafio4();

    Serial.println("Calculando resultado...");
    Serial2.write('C');
    delay(t_calculo);

    Serial2.write('F');
    Serial2.write(acertos);
    delay(t_final);
}

void loop() {}

void led_acerto() {
    digitalWrite(led_desafio[posicao], HIGH);
}

void led_erro() {
    for (int k = 0; k < 3; k++) {
        digitalWrite(led_desafio[posicao], HIGH);
        delay(150);
        digitalWrite(led_desafio[posicao], LOW);
        delay(150);
    }
}

void tempo_esgotado() {
    Serial.println("TEMPO ESGOTADO...");
    Serial2.write('E');
    led_erro();
    delay(t_resultado);
}

void desafio4() {
    while (Serial2.available()) Serial2.read();

    char senha[5];

    for (int x = 0; x < 4; x++) {
        senha[x] = random(1, 10) + '0';
    }
    senha[4] = '\0';

    Serial.print("Desafio 4 - senha: ");
    Serial.println(senha);

    Serial2.write('4');
    Serial2.write((unsigned char)(limite / 1000));

    for (int i = 0; i < 4; i++) {
        Serial2.write(senha[i]);
    }

    unsigned long inicio = millis();

    while (millis() - inicio < limite + 1500) {
        if (Serial2.available()) {
            char resultado = Serial2.read();
            String senha_digitada = Serial2.readStringUntil('\n');
            Serial.print("Senha digitada: ");
            Serial.println(senha_digitada);

            if (resultado == 'A') {
                acertos++;
                Serial.println("Senha correta!");
                led_acerto();
                delay(t_resultado);
            }
            else {
                Serial.println("Senha incorreta ou tempo esgotado!");
                led_erro();
                delay(t_resultado);
            }
            return;
        }
    }
    tempo_esgotado();
}

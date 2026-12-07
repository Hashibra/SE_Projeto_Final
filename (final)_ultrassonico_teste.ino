#include <NewPing.h>

#define TRIG_PIN 12
#define ECHO_PIN 13
#define DISTANCIA_MAXIMA 200
NewPing sonar(TRIG_PIN, ECHO_PIN, DISTANCIA_MAXIMA);

const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
const int led4 = 11;

const int margem_cm = 2;

const unsigned long t_resultado = 4000;
const unsigned long t_calculo = 4000;
const unsigned long t_final = 8000;
const unsigned long t_permanencia = 1000;

const int led_desafio[4] = {led1, led2, led3, led4};
int posicao = 0;
unsigned char acertos = 0;
unsigned long limite = 8000;

void setup() {
    Serial.begin(9600);
    Serial2.begin(9600);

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

    posicao = 0;
    desafio_sensor(1);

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

void acerto() {
    acertos++;
    Serial.println("CONCLUIDO!");
    Serial2.write('A');
    led_acerto();
    delay(t_resultado);
}

void tempo_esgotado() {
    Serial.println("TEMPO ESGOTADO...");
    Serial2.write('E');
    led_erro();
    delay(t_resultado);
}

void desafio_sensor(unsigned char desafio_atual) {
    int alvo = random(1, 7) * 5;
    Serial.print("Desafio 1 - alvo: ");
    Serial.print(alvo);
    Serial.println(" cm");

    Serial2.write('1');
    Serial2.write((unsigned char)alvo);

    unsigned long inicio = millis();
    unsigned long tempo_alvo = 0;

    while (millis() - inicio < limite) {
        int no_alvo = 0;
        int cm = sonar.ping_cm();

        if (cm > 0) {
            Serial.print("Distancia: ");
            Serial.print(cm);
            Serial.println(" cm");

            if (abs(cm - alvo) <= margem_cm) {
                no_alvo = 1;
            }
            else {
                Serial.println("Fora de alcance");
            }
        }

        if (no_alvo) {
            if (tempo_alvo == 0) {
                tempo_alvo = millis();
            }
            if (millis() - tempo_alvo >= t_permanencia) {
                acerto();
                return;
            }
        }
        else {
            tempo_alvo = 0;
        }
        delay(100);
    }
    tempo_esgotado();
}

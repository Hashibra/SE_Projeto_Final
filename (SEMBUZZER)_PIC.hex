#include <NewPing.h>

#define TRIG_PIN 12
#define ECHO_PIN 13
#define DISTANCIA_MAXIMA 200
NewPing sonar(TRIG_PIN, ECHO_PIN, DISTANCIA_MAXIMA);

const int sensor2_infra = 2;
const int pot = A5;
const int botao = 3;

const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
const int led4 = 11;
const int led_desafio[4] = {led1, led2, led3, led4};

const int MARGEM_CM = 2;
const int MARGEM_POT = 2;
const int infra_ativo = HIGH;

const unsigned long t_resultado = 4000;
const unsigned long t_calculo = 4000;
const unsigned long t_final = 8000;
const unsigned long t_permanencia = 1000;

int posicao = 0;
unsigned char acertos = 0;
unsigned char ordem[4] = {1, 2, 3, 4};

int botao_estado = HIGH;
int botao_ultimo_estado = HIGH;
unsigned long ultimo_debounce = 0;
unsigned long debounce_delay = 50;

unsigned long limite = 8000;
unsigned long limite_PIC = 9500;

void setup() {
    Serial.begin(9600);
    Serial2.begin(9600);

    pinMode(botao, INPUT_PULLUP);
    pinMode(sensor2_infra, INPUT);

    pinMode(led1, OUTPUT);
    pinMode(led2, OUTPUT);
    pinMode(led3, OUTPUT);
    pinMode(led4, OUTPUT);

    randomSeed(analogRead(A1));
}

void loop() {
    int leitura = digitalRead(botao);

    if (leitura != botao_ultimo_estado) {
        ultimo_debounce = millis();
    }

    if ((millis() - ultimo_debounce) > debounce_delay) {
        if (leitura != botao_estado) {
            botao_estado = leitura;

            if (botao_estado == LOW) {
                iniciarJogo();
            }
        }
    }

    botao_ultimo_estado = leitura;
}

void iniciarJogo() {
    acertos = 0;
    for (int i = 0; i < 4; i++) {
        digitalWrite(led_desafio[i], LOW);
    }

    while (Serial2.available()) Serial2.read();

    Serial.println("Preparando jogo...");
    Serial2.write('I');

    unsigned long espera = millis();
    while (!Serial2.available() && (millis() - espera < 2000));

    if (Serial2.available()) {
        unsigned char segundos = Serial2.read();
        if (segundos == 10 || segundos == 8 || segundos == 5) {
            limite = (unsigned long)segundos * 1000;
            limite_PIC = limite + 1500;
            Serial.print("Dificuldade: ");
            Serial.print(segundos);
            Serial.println("s");
        }
    }

    embaralhar();
    delay(5000);

    for (int x = 0; x < 4; x++) {
        posicao = x;

        if (x > 0) {
            Serial.println("Proximo desafio...");
            Serial2.write('N');
            delay(1500);
        }

        if (ordem[x] == 4) {
            desafio4();
        } 
        else {
            desafioSensor(ordem[x]);
        }
    }

    Serial.println("Calculando resultado...");
    Serial2.write('C');
    delay(t_calculo);

    mostrarResultado();
}

void embaralhar() {
    for (int pos = 3; pos > 0; pos--) {
        int numero = random(0, pos + 1);
        byte aux = ordem[pos];
        ordem[pos] = ordem[numero];
        ordem[numero] = aux;
    }
}

void acerto() {
    acertos++;
    Serial.println("CONCLUIDO!");
    Serial2.write('A');
    digitalWrite(led_desafio[posicao], HIGH);
    delay(t_resultado);
}

void tEsgotado() {
    Serial.println("TEMPO ESGOTADO...");
    Serial2.write('E');
    for (int k = 0; k < 3; k++) {
        digitalWrite(led_desafio[posicao], HIGH);
        delay(150);
        digitalWrite(led_desafio[posicao], LOW);
        delay(150);
    }
    delay(t_resultado - 900);
}

void desafioSensor(unsigned char desafio_atual) {
    int alvo = 0;

    if (desafio_atual == 1) {
        alvo = random(1, 4) * 10;
        Serial2.write('1');
        Serial2.write((unsigned char)alvo);
    } 
    else if (desafio_atual == 2) {
        Serial2.write('2');
    } 
    else if (desafio_atual == 3) {
        alvo = random(1, 11) * 10;
        Serial2.write('3');
        Serial2.write((unsigned char)alvo);
    }

    unsigned long inicio = millis();
    unsigned long t_alvo = 0;

    while (millis() - inicio < limite) {
        int no_alvo = 0;

        if (desafio_atual == 1) {
            int cm = sonar.ping_cm();

            if (cm > 0 && abs(cm - alvo) <= MARGEM_CM) 
                no_alvo = 1;
        } 
        else if (desafio_atual == 2) {
            if (digitalRead(sensor2_infra) == infra_ativo) 
                no_alvo = 1;
        } 
        else if (desafio_atual == 3) {
            int porcentagem = map(analogRead(pot), 0, 1023, 0, 100);
            if (abs(porcentagem - alvo) <= MARGEM_POT) 
                no_alvo = 1;
        }

        if (no_alvo) {
            if (t_alvo == 0)
                t_alvo = millis();
            if (millis() - t_alvo >= t_permanencia) {
                acerto();
                return;
            }
        }   
        else {
            t_alvo = 0;
        }

        delay(50);
    }

    tEsgotado();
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
    Serial2.print(senha);

    unsigned long inicio = millis();

    while (millis() - inicio < limite_PIC) {
        if (Serial2.available()) {
            char resultado = Serial2.read();

        if (resultado == 'A') {
            acertos++;
            Serial.println("CONCLUIDO!");
            digitalWrite(led_desafio[posicao], HIGH);
            delay(t_resultado);
        } 
        else {
            Serial.println("ERROU OU TEMPO ESGOTADO...");
            for (int k = 0; k < 3; k++) {
                digitalWrite(led_desafio[posicao], HIGH);
                delay(150);
                digitalWrite(led_desafio[posicao], LOW);
                delay(150);
            }
            delay(t_resultado - 900);
        }
        return;
        }
    }

    tEsgotado();
}

void mostrarResultado() {
    Serial2.write('F');
    Serial2.write(acertos);

    Serial.print("Score: ");
    Serial.print(acertos);
    Serial.println("/4");

    delay(t_final);
}

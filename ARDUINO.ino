#include <NewPing.h>

#define TRIG_PIN 12
#define ECHO_PIN 13
#define DISTANCIA_MAXIMA 200
NewPing sonar(TRIG_PIN, ECHO_PIN, DISTANCIA_MAXIMA);

const int sensor2_infra = 2;
const int pot = A5;

const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
const int led4 = 11;

const int botao = 3;

const int margem_cm = 2;
const int margem_pot = 2;
const int infra_ativo = HIGH;

const unsigned long t_resultado = 4000;
const unsigned long t_calculo = 4000;
const unsigned long t_final = 8000;
const unsigned long t_permanencia = 1000;

const int led_desafio[4] = {led1, led2, led3, led4};
int posicao = 0;
unsigned char acertos = 0;

int botao_estado = HIGH;
int botao_ultimo_estado = HIGH;
unsigned long ultimo_debounce = 0;
unsigned long debounce_delay = 50;

unsigned char ordem[4] = {1, 2, 3, 4};

unsigned long limite = 8000;

void setup() {
    Serial.begin(9600);
    Serial2.begin(9600);
    Serial2.setTimeout(100); // Evita travar 1s na leitura da String da senha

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
                acertos = 0;

                digitalWrite(led1, LOW);
                digitalWrite(led2, LOW);
                digitalWrite(led3, LOW);
                digitalWrite(led4, LOW);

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

                for (int pos = 3; pos > 0; pos--) {
                    int numero = random(0, pos + 1);
                    unsigned char aux = ordem[pos];
                    ordem[pos] = ordem[numero];
                    ordem[numero] = aux;
                }
                delay(4000); // 1s da leitura + 4s = 5s totais no PIC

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
                        desafio_sensor(ordem[x]);
                    }
                }
                Serial.println("Calculando resultado...");
                Serial2.write('C');
                delay(t_calculo);

                Serial2.write('F');
                Serial2.write(acertos);

                Serial.println("\n");
                if (acertos == 4) {
                    Serial.println("PARABENS :)");
                }
                else if (acertos == 3) {
                    Serial.println("FOI POR POUCO!");
                }
                else if (acertos >= 1) {
                    Serial.println("QUASE LA!");
                }
                else {
                    Serial.println("TENTE NOVAMENTE");
                }
                Serial.print("Score: ");
                Serial.print(acertos);
                Serial.println("/4");
                Serial.println("\n");

                delay(t_final);
            }
        }
    }
    botao_ultimo_estado = leitura;
}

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
    int alvo = 0;
    int ultima_leitura_infra = -1;

    if (desafio_atual == 1) {
        alvo = random(1, 7) * 5;
        Serial.print("Desafio 1 - alvo: ");
        Serial.print(alvo);
        Serial.println(" cm");

        Serial2.write('1');
        Serial2.write((unsigned char)alvo);
    }
    else if (desafio_atual == 2) {
        Serial.println("Desafio 2 - tampe o sensor");

        Serial2.write('2');
    }
    else if (desafio_atual == 3) {
        alvo = random(1, 11) * 10;
        Serial.print("Desafio 3 - alvo: ");
        Serial.print(alvo);
        Serial.println(" %");
        
        Serial2.write('3');
        Serial2.write((unsigned char)alvo);
    }

    unsigned long inicio = millis();
    unsigned long tempo_alvo = 0;

    while (millis() - inicio < limite) {
        int no_alvo = 0;

        if (desafio_atual == 1) {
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
        }
        else if (desafio_atual == 2) {
            int leitura = digitalRead(sensor2_infra);

            if (leitura != ultima_leitura_infra) {
                Serial.print("Infravermelho: ");
                Serial.println(leitura);

                ultima_leitura_infra = leitura;
            }
            if (leitura == infra_ativo) {
                no_alvo = 1;
            }
        }   
        else if (desafio_atual == 3) {
            int porcentagem = map(analogRead(pot), 0, 1023, 0, 100);
            Serial.print("Potenciometro: ");
            Serial.print(porcentagem);
            Serial.println(" %");

            if (abs(porcentagem - alvo) <= margem_pot) {
                no_alvo = 1;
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

const int botao = 3;

const unsigned long t_calculo = 4000;
const unsigned long t_final = 8000;

int botao_estado = HIGH;
int botao_ultimo_estado = HIGH;
unsigned long ultimo_debounce = 0;
unsigned long debounce_delay = 50;

void setup() {
    Serial.begin(9600);
    Serial2.begin(9600);

    pinMode(botao, INPUT_PULLUP);
    Serial.println("Aguardando botao...");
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
                while (Serial2.available()) Serial2.read();

                Serial.println("Preparando jogo...");
                Serial2.write('I');
                delay(5000);
                while (Serial2.available()) Serial2.read();

                Serial.println("Calculando resultado...");
                Serial2.write('C');
                delay(t_calculo);

                Serial2.write('F');
                Serial2.write((unsigned char)0);
                delay(t_final);
                Serial.println("Aguardando botao...");
            }
        }
    }
    botao_ultimo_estado = leitura;
}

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

const int MARGEM_CM = 5;
const int MARGEM_POT = 5;
const int IR_TAPADO = HIGH;

const unsigned long TEMPO_RESULTADO = 4000;
const unsigned long TEMPO_CALCULANDO = 4000;
const unsigned long TEMPO_FINAL = 8000;

const int led_desafio[4] = {led1, led2, led3, led4};
int posicao = 0;
byte acertos = 0;

int botao_estado = HIGH;
int botao_ultimo_estado = HIGH;
unsigned long ultimo_debounce = 0;
unsigned long debounce_delay = 50;

byte ordem[4] = {1, 2, 3, 4};

unsigned long LIMITE = 8000;
unsigned long LIMITE_PIC = 9500;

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
        jogar();
      }
    }
  }

  botao_ultimo_estado = leitura;
}

void jogar() {
  acertos = 0;

  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);
  digitalWrite(led4, LOW);

  while (Serial2.available()) Serial2.read();

  Serial.println("Preparando jogo...");
  Serial2.write('I');

  unsigned long espera = millis();
  while (!Serial2.available() && (millis() - espera < 2000));
  if (Serial2.available()) {
    byte segundos = Serial2.read();
    if (segundos == 10 || segundos == 8 || segundos == 5) {
      LIMITE = (unsigned long)segundos * 1000;
      LIMITE_PIC = LIMITE + 1500;
      Serial.print("Dificuldade escolhida: ");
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

    switch (ordem[x]) {
      case 1: desafio1(); 
        break;
      case 2: desafio2(); 
        break;
      case 3: desafio3(); 
        break;
      case 4: desafio4(); 
        break;
    }
  }

  Serial.println("Calculando resultado...");
  Serial2.write('C');
  delay(TEMPO_CALCULANDO);

  mostrarResultado();
}

void embaralhar() {
  for (int posicao = 3; posicao > 0; posicao--) {
    int numero = random(0, x + 1);
    byte aux = ordem[posicao];
    ordem[posicao] = ordem[numero];
    ordem[numero] = aux;
  }
}

void apagarLeds() {
  for (int N_led = 0; N_led < 4; N_led++) {
    digitalWrite(led_desafio[N_LED], LOW);
  }
}

void ledAcerto() {
  digitalWrite(led_desafio[posicao], HIGH);
}

void ledErro() {
  for (int k = 0; k < 3; k++) {
    digitalWrite(led_desafio[posicao], HIGH);
    delay(150);
    digitalWrite(led_desafio[posicao], LOW);
    delay(150);
  }
}

void mostrarResultado() {
  Serial2.write('F');
  Serial2.write(acertos);

  Serial.println();
  if (acertos == 4) {
    Serial.println("PARABENS :)");
  } else if (acertos == 3) {
    Serial.println("QUASE LA!");
  } else if (acertos >= 1) {
    Serial.println("FOI POR POUCO!");
  } else {
    Serial.println("TENTE NOVAMENTE");
  }
  Serial.print("Score: ");
  Serial.print(acertos);
  Serial.println("/4");
  Serial.println();

  delay(TEMPO_FINAL);
}

void acerto() {
  acertos++;
  Serial.println("CONCLUIDO!");
  Serial2.write('A');
  ledAcerto();
  delay(TEMPO_RESULTADO);
}

void tempoEsgotado() {
  Serial.println("TEMPO ESGOTADO...");
  Serial2.write('E');
  ledErro();
  delay(TEMPO_RESULTADO - 900);
}

void desafio1() {
  int alvo = random(1, 16) * 10;
  Serial.print("Desafio 1 - alvo: ");
  Serial.print(alvo);
  Serial.println(" cm");

  Serial2.write('1');
  Serial2.write((byte)alvo);

  unsigned long inicio = millis();
  while (millis() - inicio < LIMITE) {
    int cm = sonar.ping_cm();

    if (cm > 0) {
      Serial.print("Distancia: ");
      Serial.print(cm);
      Serial.println(" cm");

      if (abs(cm - alvo) <= MARGEM_CM) {
        acerto();
        return;
      }
    } else {
      Serial.println("Fora de alcance");
    }

    delay(100);
  }

  tempoEsgotado();
}

void desafio2() {
  int ultimaLeitura = -1;

  Serial.println("Desafio 2 - tampe o sensor");
  Serial2.write('2');

  unsigned long inicio = millis();
  while (millis() - inicio < LIMITE) {
    int leitura = digitalRead(sensor2_infra);

    if (leitura != ultimaLeitura) {
      Serial.print("Infravermelho: ");
      Serial.println(leitura);
      ultimaLeitura = leitura;
    }

    if (leitura == IR_TAPADO) {
      acerto();
      return;
    }
    delay(20);
  }

  tempoEsgotado();
}

void desafio3() {
  int alvo = random(1, 11) * 10;

  Serial.print("Desafio 3 - alvo: ");
  Serial.print(alvo);
  Serial.println(" %");

  Serial2.write('3');
  Serial2.write((byte)alvo);

  unsigned long inicio = millis();
  while (millis() - inicio < LIMITE) {
    int porcentagem = map(analogRead(pot), 0, 1023, 0, 100);

    Serial.print("Potenciometro: ");
    Serial.print(porcentagem);
    Serial.println(" %");

    if (abs(porcentagem - alvo) <= MARGEM_POT) {
      acerto();
      return;
    }

    delay(50);
  }

  tempoEsgotado();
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
  Serial2.write((byte)(LIMITE / 1000));
  for (int i = 0; i < 4; i++) {
    Serial2.write(senha[i]);
  }

  unsigned long inicio = millis();

  while (millis() - inicio < LIMITE_PIC) {
    if (Serial2.available()) {
      char resultado = Serial2.read();
      Serial.print("PIC respondeu: ");
      Serial.println(resultado);

      if (resultado == 'A') {
        acertos++;
        Serial.println("CONCLUIDO!");
        ledAcerto();
        delay(TEMPO_RESULTADO);
      } else {
        Serial.println("ERROU OU TEMPO ESGOTADO...");
        ledErro();
        delay(TEMPO_RESULTADO - 900);
      }
      return;
    }
  }

  Serial.println("SEM RESPOSTA DO PIC...");
  ledErro();
  delay(TEMPO_RESULTADO - 900);
}

# Bop It! para a Terceira Idade
Projeto final da disciplina **Sistemas Embarcados** da UNIFESP, 02/2026.

## Sobre o projeto
O Bop It! original pede ações rápidas ao jogador, como apertar, girar e puxar. Esta versão mantém a ideia, mas troca a pressa por desafios simples e com tempo ajustável, para que cada pessoa escolha o ritmo mais confortável. O objetivo é oferecer um jogo acessível à terceira idade que promova o **envelhecimento ativo**, estimulando funções cognitivas como atenção, memória de curto prazo e raciocínio, além da coordenação motora e da autonomia do jogador. O projeto está alinhado à **ODS 3 – Saúde e Bem-Estar**.

Tecnicamente, o jogo é uma reprodução do Bop It! com dois microcontroladores trocando dados por **USART**: um **Arduino Mega 2560**, responsável pelos sensores e pela lógica do jogo, e um **PIC18F4520**, responsável pela interface com o jogador (LCD, buzzer, teclado e dificuldade). A comunicação entre eles é **assíncrona** e **full duplex**: cada placa transmite e recebe em linhas separadas (TX e RX), sem sinal de clock compartilhado.

## Estrutura do repositório
### Código principal
- [`ARDUINO.ino`](ARDUINO.ino): código completo do Arduino Mega 2560 (sensores, lógica do jogo, LEDs e monitor serial).
- [`PIC.c`](PIC.c): código completo do PIC18F4520 (LCD, buzzer, teclado e dificuldade), escrito no mikroC PRO for PIC.

### Códigos de teste
Antes de integrar tudo, cada parte do projeto foi testada separadamente. Esses códigos servem para validar uma peça de cada vez e ajudam a identificar se um problema vem do hardware ou da lógica do jogo.

- [`(final)_botao_teste.ino`](%28final%29_botao_teste.ino): teste do botão.
- [`(final)_dificuldade_teste.ino`](%28final%29_dificuldade_teste.ino): teste da escolha de dificuldade.
- [`(final)_infravermelho_teste.ino`](%28final%29_infravermelho_teste.ino): teste do sensor infravermelho.
- [`(final)_potenciometro_teste.ino`](%28final%29_potenciometro_teste.ino): teste do potenciômetro.
- [`(final)_teclado_teste.ino`](%28final%29_teclado_teste.ino): teste do teclado matricial.
- [`(final)_ultrassonico_teste.ino`](%28final%29_ultrassonico_teste.ino): teste do sensor ultrassônico.

## Como o jogo funciona?
O jogador aperta o botão START e passa por **4 desafios**, em ordem aleatória e sem repetição. Cada desafio tem um tempo limite definido pela dificuldade escolhida no trimpot do PIC. As instruções aparecem no LCD, o andamento aparece no monitor serial do Arduino e o resultado de cada desafio acende (ou pisca) um LED.

**Fluxo de uma partida:**
1. O PIC fica em espera mostrando **BOP IT! / APERTE O BOTAO**.
2. O jogador aperta o botão START no Arduino.
3. O Arduino envia o comando de início ao PIC, que lê o trimpot, define o tempo limite (10, 8 ou 5 s) e devolve esse valor ao Arduino. O LCD mostra **PREPARANDO JOGO** e toca a melodia de início.
4. O Arduino sorteia a ordem dos 4 desafios por meio do algoritmo de Fisher-Yates e começa o primeiro.
5. Em cada desafio, o LCD mostra a instrução, o Arduino valida o resultado, o LED correspondente indica acerto ou erro e o PIC toca o som e mostra a mensagem. Entre um desafio e outro, o LCD mostra **PROXIMO DESAFIO...**.
6. Depois do último desafio, o LCD mostra **CALCULANDO RESULTADO...** e, em seguida, a mensagem final com o placar.
7. O PIC volta à tela inicial e uma nova partida pode começar.

## Desafios
### Desafio 1 [Sensor Ultrassônico (HC-SR04)]
**Objetivo:** posicionar a mão a uma distância sorteada (5 a 30 cm, de 5 em 5).
**Condição de acerto:** ficar a ±2 cm do alvo por 1 s contínuo dentro do tempo limite.
**LCD:** `MOVA A MAO!` e, na segunda linha, a distância alvo (`Cm: X cm`).
**Observação:** se o sensor não obtiver leitura válida (nenhum objeto no alcance de 200 cm), o jogador é considerado fora do alvo e a contagem de 1 s reinicia.

### Desafio 2 [Sensor Infravermelho]
**Objetivo:** tampar o sensor.
**Condição de acerto:** manter o sensor tampado por 1 s contínuo dentro do tempo limite.
**LCD:** `TAMPE O SENSOR!`

### Desafio 3 [Potenciômetro B10K]
**Objetivo:** girar o potenciômetro até uma porcentagem sorteada (10% a 100%, de 10 em 10).
**Condição de acerto:** ficar a ±2% do alvo por 1 s contínuo dentro do tempo limite.
**LCD:** `GIRE O EIXO!` e, na segunda linha, o alvo (`Alvo: X %`).
**Observação:** o Arduino converte a leitura analógica (0 a 1023) em porcentagem (0 a 100) para comparar com o alvo.

### Desafio 4 [Teclado Matricial 3x3]
**Objetivo:** digitar no teclado a senha de 4 dígitos mostrada no LCD (dígitos de 1 a 9).
**Condição de acerto:** senha digitada corretamente dentro do tempo limite.
**LCD:** `DIGITE!` na primeira linha e a senha sorteada na segunda.
**Como funciona:** a senha é sorteada pelo Arduino e enviada ao PIC. O PIC varre o teclado e espera o jogador soltar cada tecla antes de aceitar a próxima. Ao completar 4 dígitos, compara com a senha e envia o resultado ao Arduino. Se o tempo acabar antes, o PIC envia o que foi digitado até ali e conta como erro.

## Dificuldade
O trimpot da placa do PIC, ligado ao AN0, é lido no início de cada partida e define o tempo limite de **todos** os desafios:

- Trimpot no início do curso: **10 s** por desafio.
- Trimpot na posição intermediária: **8 s** por desafio.
- Trimpot no fim do curso: **5 s** por desafio.

O PIC divide a leitura do ADC em três faixas iguais e envia o valor escolhido ao Arduino em 1 byte, logo após receber o comando de início.

## Resultado final
Exibido no LCD e no monitor serial, com um som diferente para cada faixa. A segunda linha do LCD sempre mostra `Score: X/4`.

- **4 acertos:** `PARABÉNS :)`, com o som de vitória total.
- **3 acertos:** `FOI POR POUCO!`, com o som de vitória parcial.
- **2 acertos:** `QUASE LÁ!`, com o som de vitória parcial.
- **1 acerto:** `QUASE LÁ!`, com o som de derrota.
- **0 acertos:** `TENTE NOVAMENTE`, com o som de derrota.

## Feedback ao jogador
**LEDs (Arduino).**
São 4 LEDs, um para cada posição da partida, acesos da esquerda para a direita conforme os desafios terminam.
- **Acerto:** o LED acende e fica aceso.
- **Erro ou tempo esgotado:** o LED pisca 3 vezes e continua apagado.

**Mensagens de cada desafio (PIC).**
- Acerto: `CONCLUIDO!`.
- Tempo esgotado: `TEMPO ESGOTADO!`.
- Senha errada (desafio 4): `SENHA ERRADA!`.

Os resultados de acerto e erro permanecem na tela por 4 s antes do próximo desafio.

## Divisão de tarefas
**Arduino Mega 2560**
- Lê os sensores (ultrassônico, infravermelho e potenciômetro) e o botão START (com debounce de 50 ms).
- Sorteia a ordem dos desafios (embaralhamento Fisher-Yates), os alvos e a senha do desafio 4.
- Controla o tempo, valida os acertos e conta o placar.
- Aciona os 4 LEDs de resultado.
- Mostra o andamento do jogo no monitor serial (9600 baud).

**PIC18F4520**
- Exibe instruções e resultados no LCD 16x2.
- Toca os sons de cada situação no buzzer (PWM).
- Lê o teclado matricial e confere a senha no desafio 4.
- Lê o trimpot de dificuldade (ADC) e envia o tempo ao Arduino.

## Materiais
- 1 Arduino Mega 2560.
- 1 placa com PIC18F4520 (com LCD 16x2, buzzer e trimpot de dificuldade).
- 1 gravador MicroICD (compatível com PICkit 2).
- 1 sensor ultrassônico HC-SR04.
- 1 módulo sensor infravermelho.
- 1 potenciômetro B10K.
- 1 teclado matricial 3x3.
- 1 botão (push button).
- 4 LEDs com resistores de 330 Ω.
- Jumpers e protoboard.

## Hardware
### Arduino Mega 2560
- **Botão START** (`INPUT_PULLUP`): pino 3.
- **Sensor infravermelho:** pino 2.
- **Sensor ultrassônico:** TRIG no pino 12 e ECHO no pino 13.
- **Potenciômetro (desafio 3):** pino A5.
- **LEDs de acerto/erro (desafios 1 a 4):** pinos 8, 9, 10 e 11, cada um com resistor de 330 Ω.
- **Comunicação com o PIC:** Serial2 (TX2 e RX2).

### PIC18F4520
- **LCD:** RS em RE2, EN em RE1 e D4 a D7 em RD4 a RD7.
- **Teclado matricial 3x3:** linhas em RD1, RD2 e RD3; colunas em RB0, RB1 e RB2 (com pull-up interno do PORTB).
- **Trimpot de dificuldade:** RA0 (AN0).
- **Buzzer:** RC1 (saída do PWM2).
- **USART:** RC6 (TX) e RC7 (RX).

### Ligação entre as placas
- TX2 do Arduino no RX do PIC.
- TX do PIC no RX2 do Arduino.
- **GND em comum** entre as duas placas.
- Comunicação a **9600 baud**, 8 bits de dados, sem paridade, 1 stop bit.
- Ambas as placas operam com lógica de 5 V.

## Protocolo de comunicação (USART)
Cada mensagem começa com um caractere de comando, seguido dos bytes de dados quando houver.

### Arduino → PIC
- `'I'`: inicia o jogo. O PIC responde com a dificuldade.
- `'1'` + alvo em cm: desafio 1 (ultrassônico).
- `'2'`: desafio 2 (infravermelho).
- `'3'` + alvo em %: desafio 3 (potenciômetro).
- `'4'` + tempo em s + 4 caracteres da senha: desafio 4 (teclado).
- `'A'`: desafio concluído.
- `'E'`: tempo esgotado.
- `'N'`: próximo desafio.
- `'C'`: calculando resultado.
- `'F'` + número de acertos: fim de jogo, o PIC exibe o resultado.

### PIC → Arduino
- 1 byte (10, 8 ou 5): tempo limite escolhido, enviado após receber `'I'`.
- `'A'` + senha digitada + `'\n'`: desafio 4 correto.
- `'E'` + senha digitada + `'\n'`: desafio 4 errado ou tempo esgotado.

### Exemplo de uma partida
```
Arduino → PIC : 'I'
PIC → Arduino : 8                 (dificuldade: 8 s)
Arduino → PIC : '3' 60            (desafio 3, alvo 60%)
Arduino → PIC : 'A'               (acertou)
Arduino → PIC : 'N'               (próximo desafio)
Arduino → PIC : '4' 8 '1' '5' '2' '9'
PIC → Arduino : 'A' "1529" '\n'   (senha correta)
...
Arduino → PIC : 'C'               (calculando)
Arduino → PIC : 'F' 3             (3 acertos)
```

## Sons (buzzer)
O PIC toca uma melodia curta para cada situação: início, próximo desafio, acerto, erro, vitória total, vitória parcial e derrota. Os sons são gerados com o módulo PWM2 (pino RC1) com 50% de duty, em frequências de 600 Hz a 2400 Hz. Melodias de acerto e vitória usam notas ascendentes; erro e derrota usam notas descendentes.

## Como o código funciona
### Arduino (`ARDUINO.ino`)
- `setup()`: inicia `Serial` (monitor) e `Serial2` (PIC) a 9600 baud, configura os pinos e inicializa o gerador de números aleatórios com uma leitura analógica do pino A1.
- `loop()`: espera o botão START (com debounce). Ao apertar, zera o placar e os LEDs, envia `'I'`, lê a dificuldade, embaralha a ordem dos desafios, executa os 4 desafios, envia `'C'` e `'F'` com o placar e imprime o resultado no monitor.
- `desafio_sensor(n)`: trata os desafios 1, 2 e 3. Sorteia o alvo, avisa o PIC, e a cada 100 ms lê o sensor. Se o jogador permanecer no alvo por 1 s, chama `acerto()`; se o tempo acabar, chama `tempo_esgotado()`.
- `desafio4()`: sorteia a senha, envia ao PIC e espera a resposta do PIC por até o tempo limite mais 1,5 s de margem.
- `acerto()` / `tempo_esgotado()`: atualizam o placar, avisam o PIC e acionam o LED.
- `led_acerto()` / `led_erro()`: controlam o LED da posição atual.

### PIC (`PIC.c`)
- `main()`: configura portas, ADC, UART e LCD e fica em um laço de dois estados: **espera** (tela inicial) e **jogando** (interpreta os comandos recebidos pela USART).
- `dific()`: lê o AN0 e devolve 10, 8 ou 5 conforme a faixa do trimpot.
- `desafio4()`: recebe tempo e senha, mostra no LCD, varre o teclado a cada 10 ms, compara a senha digitada e responde ao Arduino.
- `teclado()`: varredura do teclado 3x3, colocando uma linha por vez em nível baixo e lendo as colunas.
- `resultado()`: mostra a mensagem final e toca o som correspondente.
- `tocarPWM()` e funções `som...()`: geram as melodias no buzzer.

## Como executar
1. **Arduino Mega:** instale a biblioteca **NewPing** (Gerenciador de Bibliotecas da IDE), abra o `.ino` e faça o upload.
2. **PIC18F4520, compilação:** compile o `.c` no **mikroC PRO for PIC** (oscilador configurado conforme sua placa). O compilador gera o arquivo `.hex`.
3. **PIC18F4520, gravação:** conecte o gravador **MicroICD** ao PIC, abra o **PICkit2 Programmer**, selecione o PIC18F4520, importe o arquivo `.hex` (menu *File > Import Hex*) e clique em *Write*.
4. Faça as ligações da seção de hardware, incluindo o GND em comum.
5. Abra o monitor serial do Arduino a **9600 baud** para acompanhar o jogo.
6. Gire o trimpot do PIC para a dificuldade desejada.
7. Aperte o botão START e jogue.

## Bibliotecas e ferramentas
- Arduino IDE + biblioteca `NewPing`.
- mikroC PRO for PIC (bibliotecas `Lcd`, `ADC`, `UART` e `PWM`) para escrever e compilar o código do PIC.
- PICkit2 Programmer (software) para gravar o `.hex` no PIC, usando o gravador MicroICD.

## Autoria e agradecimentos
Luana Cabral Hashimoto – Sistemas Embarcados, UNIFESP – 02/2026.

Agradecimentos a Docente Fernanda Quelho Rossi e ao Técnico Adriano Brandão.

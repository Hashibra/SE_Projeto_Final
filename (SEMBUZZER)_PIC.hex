sbit LCD_RS at RE2_bit;
sbit LCD_EN at RE1_bit;
sbit LCD_D4 at RD4_bit;
sbit LCD_D5 at RD5_bit;
sbit LCD_D6 at RD6_bit;
sbit LCD_D7 at RD7_bit;

sbit LCD_RS_Direction at TRISE2_bit;
sbit LCD_EN_Direction at TRISE1_bit;
sbit LCD_D4_Direction at TRISD4_bit;
sbit LCD_D5_Direction at TRISD5_bit;
sbit LCD_D6_Direction at TRISD6_bit;
sbit LCD_D7_Direction at TRISD7_bit;

char lerUART() {
    while (!UART1_Data_Ready());
    return UART1_Read();
}

char teclado() {
    // Linha 1 (1, 2, 3) -> RD3
    LATD0_bit = 1; LATD1_bit = 1; LATD2_bit = 1; LATD3_bit = 0;
    Delay_us(50);
    if (PORTB.B0 == 0) return '1';
    if (PORTB.B1 == 0) return '2';
    if (PORTB.B2 == 0) return '3';

    // Linha 2 (4, 5, 6) -> RD2
    LATD0_bit = 1; LATD1_bit = 1; LATD2_bit = 0; LATD3_bit = 1;
    Delay_us(50);
    if (PORTB.B0 == 0) return '4';
    if (PORTB.B1 == 0) return '5';
    if (PORTB.B2 == 0) return '6';

    // Linha 3 (7, 8, 9) -> RD1
    LATD0_bit = 1; LATD1_bit = 0; LATD2_bit = 1; LATD3_bit = 1;
    Delay_us(50);
    if (PORTB.B0 == 0) return '7';
    if (PORTB.B1 == 0) return '8';
    if (PORTB.B2 == 0) return '9';

    LATD0_bit = 1; LATD1_bit = 1; LATD2_bit = 1; LATD3_bit = 1;
    return 0;
}

unsigned char dific() {
    unsigned int ler = ADC_Read(0);

    if (ler < 341) return 10;
    if (ler < 682) return 8;
    return 5;
}

void resultado(unsigned char ac) {
    char t[17];
    Lcd_Cmd(_LCD_CLEAR);

    if (ac == 4)      Lcd_Out(1, 3, "PARABENS :)");     // 11 chars -> col 3
    else if (ac == 3) Lcd_Out(1, 4, "QUASE LA!");       // 9 chars  -> col 4
    else if (ac >= 1) Lcd_Out(1, 2, "FOI POR POUCO!");  // 14 chars -> col 2
    else              Lcd_Out(1, 1, "TENTE NOVAMENTE"); // 15 chars -> col 1

    sprintf(t, "Score: %d/4", (int)ac);
    Lcd_Out(2, 4, t);                                   // 10 chars -> col 4
}

void desafio4() {
    char senha[5];
    char digitado[5];
    unsigned int t = 0;
    unsigned int limite_ms = (unsigned int)lerUART() * 1000u;
    unsigned char posicao = 0;
    char tecla = 0;

    for (posicao = 0; posicao < 4; posicao++) {
        senha[posicao] = lerUART();
    }
    senha[4] = '\0';

    Lcd_Cmd(_LCD_CLEAR);
    Lcd_Out(1, 5, "DIGITE!");   // 7 chars -> col 5
    Lcd_Out(2, 7, senha);       // 4 chars -> col 7

    posicao = 0;

    while (t < limite_ms) {
        tecla = teclado();

        if (tecla >= '1' && tecla <= '9') {
            digitado[posicao] = tecla;
            posicao++;

            while (teclado() != 0 && t < limite_ms) {
                Delay_ms(10);
                t += 10;
            }

            if (posicao == 4) {
                digitado[4] = '\0';
                Lcd_Cmd(_LCD_CLEAR);

                if (strcmp(digitado, senha) == 0) {
                    Lcd_Out(1, 4, "CONCLUIDO!");    // 10 chars -> col 4
                    UART1_Write('A');
                } else {
                    Lcd_Out(1, 2, "SENHA ERRADA!"); // 13 chars -> col 2
                    UART1_Write('E');
                }
                return;
            }
        }

        Delay_ms(10);
        t += 10;
    }

    Lcd_Cmd(_LCD_CLEAR);
    Lcd_Out(1, 1, "TEMPO ESGOTADO!"); // 15 chars -> col 1
    UART1_Write('E');
}

void main() {
    char comando;
    unsigned char alvo;
    unsigned char ac;
    unsigned char t_dific;
    bit jogando;
    char t[17];

    TRISA0_bit = 1;
    ADC_Init();
    ADCON1 = 0x0E;
    CMCON = 0x07;

    INTCON2.RBPU = 0;
    TRISB = 0x07;
    TRISD = 0x00;
    LATD = 0x0F;

    UART1_Init(9600);
    Delay_ms(100);
    Lcd_Init();
    Lcd_Cmd(_LCD_CURSOR_OFF);

    jogando = 0;

    while (1) {
        if (!jogando) {
            Lcd_Cmd(_LCD_CLEAR);
            Delay_ms(300);
            Lcd_Out(1, 5, "BOP IT!");        // 7 chars  -> col 5
            Lcd_Out(2, 2, "APERTE O BOTAO"); // 14 chars -> col 2
            Delay_ms(300);

            if (UART1_Data_Ready()) {
                comando = UART1_Read();
                if (comando == 'I') {
                    t_dific = dific();
                    UART1_Write(t_dific);

                    Lcd_Cmd(_LCD_CLEAR);
                    Lcd_Out(1, 4, "PREPARANDO"); // 10 chars -> col 4
                    Lcd_Out(2, 7, "JOGO");       // 4 chars  -> col 7
                    jogando = 1;
                }
            }
        } else if (UART1_Data_Ready()) {
            comando = UART1_Read();

            switch (comando) {
                case '1':
                    alvo = lerUART();
                    Lcd_Cmd(_LCD_CLEAR);
                    Lcd_Out(1, 3, "MOVA A MAO!");        // 11 chars -> col 3
                    sprintf(t, "Cm: %d cm", (int)alvo);
                    Lcd_Out(2, 4, t);                    // 9 chars  -> col 4
                    break;

                case '2':
                    Lcd_Cmd(_LCD_CLEAR);
                    Lcd_Out(1, 1, "TAMPE O SENSOR!");    // 15 chars -> col 1
                    break;

                case '3':
                    alvo = lerUART();
                    Lcd_Cmd(_LCD_CLEAR);
                    Lcd_Out(1, 3, "GIRE O EIXO!");       // 12 chars -> col 3
                    sprintf(t, "Alvo: %d %%", (int)alvo);
                    Lcd_Out(2, 4, t);                    // 10 chars -> col 4
                    break;

                case '4':
                    desafio4();
                    break;

                case 'A':
                    Lcd_Cmd(_LCD_CLEAR);
                    Lcd_Out(1, 4, "CONCLUIDO!");         // 10 chars -> col 4
                    break;

                case 'E':
                    Lcd_Cmd(_LCD_CLEAR);
                    Lcd_Out(1, 1, "TEMPO ESGOTADO!");    // 15 chars -> col 1
                    break;

                case 'N':
                    Lcd_Cmd(_LCD_CLEAR);
                    Lcd_Out(1, 5, "PROXIMO");            // 7 chars  -> col 5
                    Lcd_Out(2, 4, "DESAFIO...");         // 10 chars -> col 4
                    break;

                case 'C':
                    Lcd_Cmd(_LCD_CLEAR);
                    Lcd_Out(1, 4, "CALCULANDO");         // 10 chars -> col 4
                    Lcd_Out(2, 3, "RESULTADO...");       // 12 chars -> col 3
                    break;

                case 'F':
                    ac = lerUART();
                    resultado(ac);
                    Delay_ms(8000);
                    jogando = 0;
                    break;
            }
        }
    }
}

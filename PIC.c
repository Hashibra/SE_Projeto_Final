sbit LCD_RS at RE2_bit;  
sbit LCD_EN at RE1_bit;  
sbit LCD_D7 at RD7_bit;  
sbit LCD_D6 at RD6_bit;  
sbit LCD_D5 at RD5_bit;  
sbit LCD_D4 at RD4_bit;  

sbit LCD_RS_Direction at TRISE2_bit;  
sbit LCD_EN_Direction at TRISE1_bit;  
sbit LCD_D7_Direction at TRISD7_bit;  
sbit LCD_D6_Direction at TRISD6_bit;  
sbit LCD_D5_Direction at TRISD5_bit;  
sbit LCD_D4_Direction at TRISD4_bit;  

void tocarPWM(unsigned int frequencia, unsigned int duracao_ms) {
	switch (frequencia) {
		case 600:  PWM2_Init(600);  break;
		case 700:  PWM2_Init(700);  break;
		case 800:  PWM2_Init(800);  break;
		case 900:  PWM2_Init(900);  break;
		case 1000: PWM2_Init(1000); break;
		case 1200: PWM2_Init(1200); break;
		case 1400: PWM2_Init(1400); break;
		case 1600: PWM2_Init(1600); break;
		case 2000: PWM2_Init(2000); break;
		case 2400: PWM2_Init(2400); break;
		default:   PWM2_Init(1000); break;
	}
	PWM2_Set_Duty(127);
	PWM2_Start();
	VDelay_ms(duracao_ms);
	PWM2_Stop();
	PORTC.RC1 = 1;
}

void somInicio() {
	tocarPWM(1000, 90);
	Delay_ms(20);
	tocarPWM(1400, 90);
	Delay_ms(20);
	tocarPWM(1600, 90);
	Delay_ms(20);
	tocarPWM(2000, 180);
}

void somProximo() {
	tocarPWM(1000, 70);
	Delay_ms(30);
	tocarPWM(1400, 110);
}

void somAcerto() {
	tocarPWM(1400, 75);
	Delay_ms(15);
	tocarPWM(1600, 75);
	Delay_ms(15);
	tocarPWM(2400, 150);
}

void somErro() {
	tocarPWM(800, 160);
	Delay_ms(30);
	tocarPWM(600, 280);
}

void somVitoriaTotal() {
	tocarPWM(1000, 110);
	Delay_ms(20);
	tocarPWM(1400, 110);
	Delay_ms(20);
	tocarPWM(1600, 110);
	Delay_ms(20);
	tocarPWM(2000, 220);
	Delay_ms(40);
	tocarPWM(1600, 110);
	Delay_ms(20);
	tocarPWM(2400, 450);
}

void somVitoriaParcial() {
	tocarPWM(1000, 120);
	Delay_ms(25);
	tocarPWM(1200, 120);
	Delay_ms(25);
	tocarPWM(1400, 150);
	Delay_ms(35);
	tocarPWM(1200, 110);
	Delay_ms(20);
	tocarPWM(1600, 320);
}

void somDerrotaTotal() {
	tocarPWM(1000, 180);
	Delay_ms(30);
	tocarPWM(900, 180);
	Delay_ms(30);
	tocarPWM(800, 180);
	Delay_ms(30);
	tocarPWM(700, 220);
	Delay_ms(40);
	tocarPWM(600, 500);
}

char teclado() {
	LATD.RD0 = 1; LATD.RD1 = 1; LATD.RD2 = 1; LATD.RD3 = 0;
	Delay_us(50);
	if (PORTB.RB0 == 0) return '1';
	if (PORTB.RB1 == 0) return '2';
	if (PORTB.RB2 == 0) return '3';

	LATD.RD0 = 1; LATD.RD1 = 1; LATD.RD2 = 0; LATD.RD3 = 1;
	Delay_us(50);
	if (PORTB.RB0 == 0) return '4';
	if (PORTB.RB1 == 0) return '5';
	if (PORTB.RB2 == 0) return '6';

	LATD.RD0 = 1; LATD.RD1 = 0; LATD.RD2 = 1; LATD.RD3 = 1;
	Delay_us(50);
	if (PORTB.RB0 == 0) return '7';
	if (PORTB.RB1 == 0) return '8';
	if (PORTB.RB2 == 0) return '9';

	LATD.RD0 = 1; LATD.RD1 = 1; LATD.RD2 = 1; LATD.RD3 = 1;
	return 0;
}

unsigned char dific() {
	unsigned int ler = ADC_Read(0);

	if (ler < 341) {
		return 10;
	}
	if (ler < 682) {
		return 8;
	} else {
		return 5;
	}
}

void resultado(unsigned char ac) {
	char t[17];

	Lcd_Cmd(_LCD_CLEAR);

	if (ac == 4) {
		Lcd_Out(1, 3, "PARABENS :)");
		sprintf(t, "Score: %d/4", (int)ac);
		Lcd_Out(2, 4, t);
		somVitoriaTotal();
		Delay_ms(6750);
	} else if (ac == 3) {
		Lcd_Out(1, 2, "FOI POR POUCO!");
		sprintf(t, "Score: %d/4", (int)ac);
		Lcd_Out(2, 4, t);
		somVitoriaParcial();
		Delay_ms(7050);
	} else if (ac == 2) {
		Lcd_Out(1, 4, "QUASE LA!");
		sprintf(t, "Score: %d/4", (int)ac);
		Lcd_Out(2, 4, t);
		somVitoriaParcial();
		Delay_ms(7050);
	} else if (ac == 1) {
		Lcd_Out(1, 4, "QUASE LA!");
		sprintf(t, "Score: %d/4", (int)ac);
		Lcd_Out(2, 4, t);
		somDerrotaTotal();
		Delay_ms(6600);
	} else {
		Lcd_Out(1, 1, "TENTE NOVAMENTE");
		sprintf(t, "Score: %d/4", (int)ac);
		Lcd_Out(2, 4, t);
		somDerrotaTotal();
		Delay_ms(6600);
	}
}

void desafio4() {
	char senha[5];
	char digitado[5];
	unsigned int t = 0;
	unsigned int limite_ms = 0;
	unsigned char dificuldade_tempo = 0;
	unsigned char posicao = 0;
	char tecla = 0;

	while (!UART1_Data_Ready());
	dificuldade_tempo = UART1_Read();
	limite_ms = dificuldade_tempo * 1000;

	for (posicao = 0; posicao < 4; posicao++) {
		while (!UART1_Data_Ready());
		senha[posicao] = UART1_Read();
	}
	senha[4] = '\0';

	Lcd_Cmd(_LCD_CLEAR);
	Lcd_Out(1, 5, "DIGITE!");
	Lcd_Out(2, 7, senha);

	posicao = 0;
	t = 0;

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
					Lcd_Out(1, 4, "CONCLUIDO!");
					UART1_Write('A');
					UART1_Write_Text(digitado);
					UART1_Write('\n');
					somAcerto();
				} else {
					Lcd_Out(1, 2, "SENHA ERRADA!");
					UART1_Write('E');
					UART1_Write_Text(digitado);
					UART1_Write('\n');
					somErro();
				}
				return;
			}
		}

		Delay_ms(10);
		t += 10;
	}

	digitado[posicao] = '\0';
	Lcd_Cmd(_LCD_CLEAR);
	Lcd_Out(1, 1, "TEMPO ESGOTADO!");
	UART1_Write('E');
	UART1_Write_Text(digitado);
	UART1_Write('\n');
	somErro();
}

void main() {
	char comando;
	unsigned char alvo;
	unsigned char ac;
	unsigned char t_dific;
	unsigned char jogando;
	char t[17];

	TRISA.RA0 = 1;
	ADC_Init();
	ADCON1 = 0x0E;

	TRISC.RC1 = 0;
	PORTC.RC1 = 1;

	INTCON2.RBPU = 0;
	TRISB = 0x07;

	TRISD = 0x00;
	LATD = 0x0F;

	UART1_Init(9600);
	Delay_ms(100);
	Lcd_Init();

	Lcd_Cmd(_LCD_CLEAR);
	Lcd_Cmd(_LCD_CURSOR_OFF);

	jogando = 0;

	while (1) {
		if (!jogando) {
			Lcd_Cmd(_LCD_CLEAR);
			Delay_ms(300);
			Lcd_Out(1, 5, "BOP IT!");
			Lcd_Out(2, 2, "APERTE O BOTAO");
			Delay_ms(300);

			if (UART1_Data_Ready()) {
				comando = UART1_Read();
				if (comando == 'I') {
					t_dific = dific();
					UART1_Write(t_dific);

					Lcd_Cmd(_LCD_CLEAR);
					Lcd_Out(1, 4, "PREPARANDO");
					Lcd_Out(2, 7, "JOGO");
					somInicio();
					jogando = 1;
				}
			}
		}
		else {
			if (UART1_Data_Ready()) {
				comando = UART1_Read();

				switch (comando) {
					case '1':
						while (!UART1_Data_Ready());
						alvo = UART1_Read();
						Lcd_Cmd(_LCD_CLEAR);
						Lcd_Out(1, 3, "MOVA A MAO!");
						sprintf(t, "Cm: %d cm", (int)alvo);
						Lcd_Out(2, 4, t);
						break;

					case '2':
						Lcd_Cmd(_LCD_CLEAR);
						Lcd_Out(1, 1, "TAMPE O SENSOR!");
						break;

					case '3':
						while (!UART1_Data_Ready());
						alvo = UART1_Read();
						Lcd_Cmd(_LCD_CLEAR);
						Lcd_Out(1, 3, "GIRE O EIXO!");
						sprintf(t, "Alvo: %d %%", (int)alvo);
						Lcd_Out(2, 4, t);
						break;

					case '4':
						desafio4();
						break;

					case 'A':
						Lcd_Cmd(_LCD_CLEAR);
						Lcd_Out(1, 4, "CONCLUIDO!");
						somAcerto();
						break;

					case 'E':
						Lcd_Cmd(_LCD_CLEAR);
						Lcd_Out(1, 1, "TEMPO ESGOTADO!");
						somErro();
						break;

					case 'N':
						Lcd_Cmd(_LCD_CLEAR);
						Lcd_Out(1, 5, "PROXIMO");
						Lcd_Out(2, 4, "DESAFIO...");
						somProximo();
						break;

					case 'C':
						Lcd_Cmd(_LCD_CLEAR);
						Lcd_Out(1, 4, "CALCULANDO");
						Lcd_Out(2, 3, "RESULTADO...");
						break;

					case 'F':
						while (!UART1_Data_Ready());
						ac = UART1_Read();
						resultado(ac);
						jogando = 0;
						break;
				}
			}
		}
	}
}

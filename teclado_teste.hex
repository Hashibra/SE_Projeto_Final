// --- Conexões do Módulo LCD na Placa (PORTD + PORTE) ---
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

// --- Pinos do Teclado Matricial (Linhas corrigidas) ---
sbit LIN1 at LATD3_bit; // Linha superior (1, 2, 3)
sbit LIN2 at LATD2_bit; // Segunda linha (4, 5, 6)
sbit LIN3 at LATD1_bit; // Terceira linha (7, 8, 9)
sbit LIN4 at LATD0_bit; // Linha inferior (<, 0, >)

// Colunas (Entradas em RB0..RB2)
sbit COL1 at PORTB.B0;
sbit COL2 at PORTB.B1;
sbit COL3 at PORTB.B2;

char ler_teclado() {
    // Linha 1: 1, 2, 3
    LIN1 = 0; LIN2 = 1; LIN3 = 1; LIN4 = 1;
    Delay_ms(2);
    if (COL1 == 0) { while(COL1 == 0); return '1'; }
    if (COL2 == 0) { while(COL2 == 0); return '2'; }
    if (COL3 == 0) { while(COL3 == 0); return '3'; }

    // Linha 2: 4, 5, 6
    LIN1 = 1; LIN2 = 0; LIN3 = 1; LIN4 = 1;
    Delay_ms(2);
    if (COL1 == 0) { while(COL1 == 0); return '4'; }
    if (COL2 == 0) { while(COL2 == 0); return '5'; }
    if (COL3 == 0) { while(COL3 == 0); return '6'; }

    // Linha 3: 7, 8, 9
    LIN1 = 1; LIN2 = 1; LIN3 = 0; LIN4 = 1;
    Delay_ms(2);
    if (COL1 == 0) { while(COL1 == 0); return '7'; }
    if (COL2 == 0) { while(COL2 == 0); return '8'; }
    if (COL3 == 0) { while(COL3 == 0); return '9'; }

    // Linha 4: <, 0, >
    LIN1 = 1; LIN2 = 1; LIN3 = 1; LIN4 = 0;
    Delay_ms(2);
    if (COL1 == 0) { while(COL1 == 0); return '<'; }
    if (COL2 == 0) { while(COL2 == 0); return '0'; }
    if (COL3 == 0) { while(COL3 == 0); return '>'; }

    return 0;
}

void main() {
    char tecla = 0;
    unsigned short pos = 0;

    ADCON1 = 0x0F;
    CMCON = 0x07;

    INTCON2.RBPU = 0;

    TRISB = 0x07;
    TRISD = 0x00;
    TRISE = 0x00;

    Delay_ms(100);
    Lcd_Init();
    Lcd_Cmd(_LCD_CLEAR);
    Lcd_Cmd(_LCD_CURSOR_OFF);

    while(1) {
        tecla = ler_teclado();

        if (tecla != 0) {
            if (pos == 32) {
                Lcd_Cmd(_LCD_CLEAR);
                pos = 0;
            }

            if (pos < 16) {
                Lcd_Chr(1, pos + 1, tecla);
            } else {
                Lcd_Chr(2, (pos - 16) + 1, tecla);
            }

            pos++;
            Delay_ms(50);
        }
    }
}

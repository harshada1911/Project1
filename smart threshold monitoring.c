
// PIC18F4520 Configuration Bit Settings

// 'C' source line config statements

// CONFIG1H
#pragma config OSC = INTIO67  // Oscillator Selection bits (Internal oscillator block, port function on RA6 and RA7)
#pragma config FCMEN = OFF      // Fail-Safe Clock Monitor Enable bit (Fail-Safe Clock Monitor disabled)
#pragma config IESO = OFF       // Internal/External Oscillator Switchover bit (Oscillator Switchover mode disabled)

// CONFIG2L
#pragma config PWRT = OFF       // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bits (Brown-out Reset disabled in hardware and software)
#pragma config BORV = 3         // Brown Out Reset Voltage bits (Minimum setting)

// CONFIG2H
#pragma config WDT = OFF        // Watchdog Timer Enable bit (WDT disabled (control is placed on the SWDTEN bit))
#pragma config WDTPS = 32768    // Watchdog Timer Postscale Select bits (1:32768)

// CONFIG3H
#pragma config CCP2MX = PORTC   // CCP2 MUX bit (CCP2 input/output is multiplexed with RC1)
#pragma config PBADEN = OFF      // PORTB A/D Enable bit (PORTB<4:0> pins are configured as analog input channels on Reset)
#pragma config LPT1OSC = OFF    // Low-Power Timer1 Oscillator Enable bit (Timer1 configured for higher power operation)
#pragma config MCLRE = ON       // MCLR Pin Enable bit (MCLR pin enabled; RE3 input pin disabled)

// CONFIG4L
#pragma config STVREN = ON      // Stack Full/Underflow Reset Enable bit (Stack full/underflow will cause Reset)
#pragma config LVP = OFF        // Single-Supply ICSP Enable bit (Single-Supply ICSP disabled)
#pragma config XINST = OFF      // Extended Instruction Set Enable bit (Instruction set extension and Indexed Addressing mode disabled (Legacy mode))

// CONFIG5L
#pragma config CP0 = OFF        // Code Protection bit (Block 0 (000800-001FFFh) not code-protected)
#pragma config CP1 = OFF        // Code Protection bit (Block 1 (002000-003FFFh) not code-protected)
#pragma config CP2 = OFF        // Code Protection bit (Block 2 (004000-005FFFh) not code-protected)
#pragma config CP3 = OFF        // Code Protection bit (Block 3 (006000-007FFFh) not code-protected)

// CONFIG5H
#pragma config CPB = OFF        // Boot Block Code Protection bit (Boot block (000000-0007FFh) not code-protected)
#pragma config CPD = OFF        // Data EEPROM Code Protection bit (Data EEPROM not code-protected)

// CONFIG6L
#pragma config WRT0 = OFF       // Write Protection bit (Block 0 (000800-001FFFh) not write-protected)
#pragma config WRT1 = OFF       // Write Protection bit (Block 1 (002000-003FFFh) not write-protected)
#pragma config WRT2 = OFF       // Write Protection bit (Block 2 (004000-005FFFh) not write-protected)
#pragma config WRT3 = OFF       // Write Protection bit (Block 3 (006000-007FFFh) not write-protected)

// CONFIG6H
#pragma config WRTC = OFF       // Configuration Register Write Protection bit (Configuration registers (300000-3000FFh) not write-protected)
#pragma config WRTB = OFF       // Boot Block Write Protection bit (Boot block (000000-0007FFh) not write-protected)
#pragma config WRTD = OFF       // Data EEPROM Write Protection bit (Data EEPROM not write-protected)

// CONFIG7L
#pragma config EBTR0 = OFF      // Table Read Protection bit (Block 0 (000800-001FFFh) not protected from table reads executed in other blocks)
#pragma config EBTR1 = OFF      // Table Read Protection bit (Block 1 (002000-003FFFh) not protected from table reads executed in other blocks)
#pragma config EBTR2 = OFF      // Table Read Protection bit (Block 2 (004000-005FFFh) not protected from table reads executed in other blocks)
#pragma config EBTR3 = OFF      // Table Read Protection bit (Block 3 (006000-007FFFh) not protected from table reads executed in other blocks)

// CONFIG7H
#pragma config EBTRB = OFF      // Boot Block Table Read Protection bit (Boot block (000000-0007FFh) not protected from table reads executed in other blocks)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>

#define _XTAL_FREQ 4000000


// LCD pins
#define RS PORTCbits.RC0

#define EN PORTCbits.RC1

#define LED1 PORTBbits.RB0
#define LED2 PORTBbits.RB1
#define LED3 PORTBbits.RB2

#define Buzzer PORTBbits.RB3


void lcd_cmd(unsigned char);
void lcd_data(unsigned char);
void lcd_init(void);
void lcd_str(const char *);
unsigned int adc_read(void);

/* ========== ADC READ FUNCTION ========== */

unsigned int adc_read(void)
{
    ADCON0bits.GO = 1;
    while (ADCON0bits.GO);
    return ((ADRESH << 8) | ADRESL);
}

/* ========== MAIN PROGRAM ========== */

void main(void)
{
    /* I/O DIRECTION */
    OSCCON= 0x62;
    TRISA = 0x01;   // RA0 input (LM35)
    TRISB = 0x00;   // LEDs + Buzzer
    TRISC = 0x00;   // RS, EN
    TRISD = 0x00;   // LCD Data D0?D7

    PORTB = 0x00;
    PORTC = 0x00;
    PORTD = 0x00;

    /* ADC CONFIGURATION */
    ADCON1 = 0x0E;   // AN0 analog, rest digital
    ADCON2 = 0x8E;   // Right justified, Fosc/8
    ADCON0 = 0x01;   // ADC ON, channel 0

    lcd_init();

    while (1)
    {
        unsigned int adc;
        float temperature;

        adc = adc_read();

        temperature = (adc * 5.0 * 100.0) / 1023.0;

        /* Display Temperature */
        lcd_cmd(0x80);
        lcd_str("Temp: ");
        lcd_data(((int)temperature / 10) + '0');
        lcd_data(((int)temperature % 10) + '0');
        lcd_data('C');

        /* Threshold Logic */
        if (temperature < 35)
        {
            PORTB = 0x01;          // Green LED
            lcd_cmd(0xC0);
            lcd_str("SAFE     ");
        }
        else if (temperature < 45)
        {
            PORTB = 0x02;          // Yellow LED
            lcd_cmd(0xC0);
            lcd_str("WARNING  ");
        }
        else
        {
            PORTB = 0x0C;          // Red LED + Buzzer
            lcd_cmd(0xC0);
            lcd_str("CRITICAL ");
        }

        __delay_ms(500);
    }
}

/* ========== LCD FUNCTIONS (8-BIT MODE) ========== */

void lcd_cmd(unsigned char cmd)
{
    RS = 0;
    PORTD = cmd;
    EN = 1;
    __delay_ms(2);
    EN = 0;
}

void lcd_data(unsigned char data)
{
    RS = 1;
    PORTD = data;
    EN = 1;
    __delay_ms(2);
    EN = 0;
}

void lcd_init(void)
{
    __delay_ms(20);
    lcd_cmd(0x38);   // 8-bit, 2-line
    __delay_ms(20);
    lcd_cmd(0x0C);   // Display ON, cursor OFF
    __delay_ms(20);
    lcd_cmd(0x06);   // Increment cursor
    __delay_ms(20);
    lcd_cmd(0x01);   // Clear display
    __delay_ms(20);
}

void lcd_str(const char *s)
{
    while (*s)
        lcd_data(*s++);
}

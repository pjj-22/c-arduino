#include <avr/io.h>
#include <util/delay.h>

#define BAUD 9600
#define UBRR_VAL (F_CPU/16/BAUD - 1)

/** You can use
 * screen /dev/cu.usbmodem1301 9600
 * in terminal instead of the Arduino serial monitor
 */
void shiftOut(uint8_t data) {
    
    PORTB &= ~(1 << PB3);
    for (int i = 0; i < 8; i++) {
        if (data & (1 << i)) {
            PORTB |= (1 << PB4);
        } else {
            PORTB &= ~(1 << PB4);
        }
        PORTB |= (1 << PB1);
        PORTB &= ~(1 << PB1);
    }
    PORTB |= (1 << PB3);
}

void sendByte(uint8_t data) {
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = data;
}

uint8_t receiveByte(void) {
    while (!(UCSR0A & (1<<RXC0)));
    return UDR0;
}

void sendString(char* str) {
    while (*str) {
        sendByte(*str);
        str++;
    }
}

int main(void) {

    // PB4 - Data goe here before clocking
    // PB1 - Pulse this to shift PB4 to register (1byte so likely 8 @ a time)
    // PB3 - Pulse to push to outputs pins Q0-Q7 (latch)
    DDRB |= (1 << DDB1) | (1 << DDB3) | (1 << DDB4);

    UBRR0H = (unsigned char)(UBRR_VAL >> 8);
    UBRR0L = (unsigned char)(UBRR_VAL);
    UCSR0B |= (1 << RXEN0) | (1 << TXEN0);
    UCSR0C |= (1 << UCSZ01) | (1 << UCSZ00);

    uint8_t leds = 0;
    while (1) {
        
        char ch = receiveByte();
        if (ch >= '0' && ch <= '7') {
            int led = ch - '0';
            leds |= (1 << led);
            shiftOut(leds);
            sendByte(ch);
            sendString(" has been lit\r\n");
        }
        if (ch == 'x') {
            leds = 0;
            shiftOut(0);
            sendString("LEDs have been cleared\r\n");

        }
    }


}
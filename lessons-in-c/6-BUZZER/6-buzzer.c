#include <avr/io.h>
#include <util/delay.h>



int main(void) {

    DDRB |= (1 << DDB4);

    while (1) {


        for (int i = 0; i < 20; i++) {
            if (i < 10) {
                PORTB |= (1 << PB4);
                _delay_ms(500);
                PORTB &= ~(1 << PB4);
                _delay_ms(500);
            } else if (i < 15) {
                PORTB |= (1 << PB4);
                _delay_ms(250);
                PORTB &= ~(1 << PB4);
                _delay_ms(250);
            } else {
                PORTB |= (1 << PB4);
                _delay_ms(100);
                PORTB &= ~(1 << PB4);
                _delay_ms(100);
            }
        }
        PORTB |= (1 << PB4);
        _delay_ms(5000);
        PORTB &= ~(1 << PB4);

    }
}
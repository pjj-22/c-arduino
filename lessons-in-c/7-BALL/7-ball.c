#include <avr/io.h>


int main(void) {

    //DDD2 = 0 for input

    PORTD |= (1 << PD2);
    DDRB |= (1 << DDB5);

    while (1){

        if (PIND & (1 << PIND2)) {
            PORTB |= (1 << PB5);
        } else {
            PORTB &= ~(1 << PB5);
        }
    }
}
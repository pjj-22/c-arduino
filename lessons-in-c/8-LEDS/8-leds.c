#include <avr/io.h>
#include <util/delay.h>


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

int main(void) {

    // PB4 - Data goe here before clocking
    // PB1 - Pulse this to shift PB4 to register (1byte so likely 8 @ a time)
    // PB3 - Pulse to push to outputs pins Q0-Q7 (latch)
    DDRB |= (1 << DDB1) | (1 << DDB3) | (1 << DDB4);

    while (1) {

    uint8_t leds = 0;
    for (int i = 0; i < 8; i++) {
        leds |= (1 << i);
        shiftOut(leds);
        _delay_ms(100);
    }
    shiftOut(0);

    _delay_ms(100);


    }


}
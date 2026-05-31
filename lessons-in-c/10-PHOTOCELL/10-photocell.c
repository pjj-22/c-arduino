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

int checkADC(void) {
    ADCSRA |= (1 << ADSC); //Have to start every time you want a conversion
    while (ADCSRA & (1 << ADSC));  
    uint8_t low = ADCL;
    uint8_t high = ADCH;
    return (high << 8) | low; 
}

int main(void) {

    // PB4 - Data goe here before clocking
    // PB1 - Pulse this to shift PB4 to register (1byte so likely 8 @ a time)
    // PB3 - Pulse to push to outputs pins Q0-Q7 (latch)
    DDRB |= (1 << DDB1) | (1 << DDB3) | (1 << DDB4);


    ADMUX |= (1 << REFS0);

    ADCSRA |= (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1); 

    int leds = 0;
    while (1) {
        //Littlt bit of just a magic number. Seemed to be about the right level for my office
        int numLEDs = checkADC() / 63;
        if (numLEDs > 8) numLEDs = 8;
        
        uint8_t leds = 0;
        for (int i = 0; i < numLEDs; i++) {
            leds |= (1 << i);
        }
        shiftOut(leds);
    }


}
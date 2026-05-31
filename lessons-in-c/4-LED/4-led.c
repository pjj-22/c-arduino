#include <avr/io.h>
#include <util/delay.h>

// #define DDR3 3
// #define DDR5 5
// #define DDR6 6

int main(void) {
    DDRD |= (1 << DDD6) | (1 << DDD5) | (1 << DDD3);

    TCCR0A |= (1 << COM0A1) | (1 << COM0B1) | (1 << WGM01) | (1 << WGM00);

    TCCR0B |= (1 << CS01) | (1 << CS00);

    TCCR2A |= (1 << COM2B1) | (1 << WGM21) | (1 << WGM20);

    TCCR2B |= (1 << CS22);    

    int red = 255;
    int green = 0;
    int blue = 0;
    while (1) {
        red = 255; green = 0; blue = 0;
        //RED
        OCR0A = red;
        //GREEN
        OCR0B = green;
        //BLUE
        OCR2B = blue;
        while(red > 0) {
            //not setting the registers directly because they are volatile
            _delay_ms(10);
            green += 1;
            red -= 1;
            OCR0A = red;
            OCR0B = green;
        }
        while(green > 0) {
            _delay_ms(10);
            green -= 1;
            blue += 1;
            OCR0B = green;
            OCR2B = blue;
        }
        while(blue > 0) {
            _delay_ms(10);
            blue -= 1;
            red += 1;
            OCR2B = blue;
            OCR0A = red;
        }
    }
    
}
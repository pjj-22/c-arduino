#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    DDRD |= (1 << DDD5);
    
    PORTB |= (1 << PORTB1) | (1 << PORTB0);

    //This line is not technically necessary since it is set to 0 automatically
    DDRB &= ~(1 << DDB1) & ~(1 << DDB0);



    while(1) {
        // So since DDB1 is set to 0/input and PORTB is set to 1, the internal pullup resistor is activated. So when the button is pressed, it registers the drop in voltage
        // SOmething that really helped for understanidng was this 
        // DDR=1, PORT=1  -> transistor drives HIGH
        // DDR=1, PORT=0  -> transistor drives LOW
        // DDR=0, PORT=1  ->  pullup resistor enabled
        // DDR=0, PORT=0  ->  floating, no pullup (generally avoid because it will get noise)
        if (!(PINB & (1 << PINB1))) {
            PORTD |= (1 << PD5); //PORTD5 == PD5
        }
        if (!(PINB & (1 << PINB0))) {
            PORTD &= ~(1 << PD5);
        }
        
    }
}
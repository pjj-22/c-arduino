#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

typedef enum {
    STATE_BOUNCING,
    STATE_AT_CENTER,
    STATE_CELEBRATING
} game_state_t;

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

volatile game_state_t state = STATE_BOUNCING;
volatile uint8_t position = 0;
volatile uint8_t speed = 255;
volatile uint16_t tick = 0;
volatile uint8_t tick_flag = 0;
volatile uint8_t score = 0;
volatile int8_t direction = 1;
volatile uint8_t button_pressed = 0;
volatile uint16_t rgb_step = 0;
volatile uint16_t celebrate_step = 0;

ISR(TIMER1_COMPA_vect) {
    tick++;
    tick_flag = 1;
}

ISR(INT0_vect) {
    button_pressed = 1;
}

int main(void) {
    DDRD |= (1 << DDD6) | (1 << DDD5) | (1 << DDD3);
    DDRB |= (1 << DDB1) | (1 << DDB3) | (1 << DDB4);

    OCR1A = 249;
    TCCR1B |= (1 << WGM12) | (1 << CS11) | (1 << CS10);
    TIMSK1 |= (1 << OCIE1A);

    EICRA |= (1 << ISC01);
    EIMSK |= (1 << INT0);

    TCCR0A |= (1 << COM0A1) | (1 << COM0B1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B |= (1 << CS01) | (1 << CS00);
    TCCR2A |= (1 << COM2B1) | (1 << WGM21) | (1 << WGM20);
    TCCR2B |= (1 << CS22);

    PORTD |= (1 << PD2);

    sei();

    while (1) {
        if (!tick_flag) continue;
        tick_flag = 0;

        if (tick >= speed) {
            tick = 0;
            if (position == 8) direction = -1;
            else if (position == 0) direction = 1;
            position += direction;
        }

        if (button_pressed) {
            button_pressed = 0;
            if (state == STATE_AT_CENTER) {
                score++;
                if (speed > 30) speed -= 45;
                state = STATE_CELEBRATING;
                celebrate_step = 0;
                OCR0A = 0;
                OCR0B = 0;
                OCR2B = 0;
            }
        }

        switch (state) {
            case STATE_BOUNCING:
                if (position == 4) {
                    state = STATE_AT_CENTER;
                    rgb_step = 0;
                } else if (position < 4) {
                    shiftOut(1 << position);
                } else {
                    shiftOut(1 << (position - 1));
                }
                break;

            case STATE_AT_CENTER:
                shiftOut(0);
                if (rgb_step < 256) {
                    OCR0A = 255 - rgb_step;
                    OCR0B = rgb_step;
                } else if (rgb_step < 512) {
                    OCR0B = 511 - rgb_step;
                    OCR2B = rgb_step - 256;
                } else {
                    OCR2B = 767 - rgb_step;
                    OCR0A = rgb_step - 512;
                }
                rgb_step++;
                if (rgb_step >= 768) rgb_step = 0;
                
                if (position != 4) {
                    state = STATE_BOUNCING;
                    OCR0A = 0;
                    OCR0B = 0;
                    OCR2B = 0;
                }
                break;

            case STATE_CELEBRATING:
                if ((celebrate_step / 100) % 2) {
                    shiftOut(255);
                } else {
                    shiftOut(0);
                }
                celebrate_step++;
                if (celebrate_step >= 1000) {
                    celebrate_step = 0;
                    state = STATE_BOUNCING;
                }
                break;
        }
    }
}
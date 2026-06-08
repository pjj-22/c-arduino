#define LATCH_PIN 11
#define CLOCK_PIN 9
#define DATA_PIN  12
#define BUTTON_PIN 2
#define RED_PIN   6
#define GREEN_PIN 5
#define BLUE_PIN  3

enum GameState {
    STATE_BOUNCING,
    STATE_AT_CENTER,
    STATE_CELEBRATING
};

volatile GameState state = STATE_BOUNCING;
volatile uint8_t position = 0;
volatile uint8_t speed = 255;
volatile uint16_t tickCount = 0;
volatile uint8_t score = 0;
volatile int8_t direction = 1;
volatile bool buttonPressed = false;

uint16_t rgbStep = 0;
uint16_t celebrateStep = 0;
unsigned long lastTick = 0;

void buttonISR() {
    buttonPressed = true;
}

void setup() {
    pinMode(LATCH_PIN, OUTPUT);
    pinMode(CLOCK_PIN, OUTPUT);
    pinMode(DATA_PIN, OUTPUT);
    pinMode(RED_PIN, OUTPUT);
    pinMode(GREEN_PIN, OUTPUT);
    pinMode(BLUE_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);
}

void updateLEDs(uint8_t data) {
    digitalWrite(LATCH_PIN, LOW);
    shiftOut(DATA_PIN, CLOCK_PIN, LSBFIRST, data);
    digitalWrite(LATCH_PIN, HIGH);
}

void clearRGB() {
    analogWrite(RED_PIN, 0);
    analogWrite(GREEN_PIN, 0);
    analogWrite(BLUE_PIN, 0);
}

void loop() {
    // tick every 1ms
    unsigned long now = millis();
    if (now == lastTick) return;
    lastTick = now;
    tickCount++;

    if (tickCount >= speed) {
        tickCount = 0;
        if (position == 8) direction = -1;
        else if (position == 0) direction = 1;
        position += direction;
    }

    if (buttonPressed) {
        buttonPressed = false;
        if (state == STATE_AT_CENTER) {
            score++;
            if (speed > 30) speed -= 45;
            state = STATE_CELEBRATING;
            celebrateStep = 0;
            clearRGB();
        }
    }

    // state machine
    switch (state) {
        case STATE_BOUNCING:
            if (position == 4) {
                state = STATE_AT_CENTER;
                rgbStep = 0;
            } else if (position < 4) {
                updateLEDs(1 << position);
            } else {
                updateLEDs(1 << (position - 1));
            }
            break;

        case STATE_AT_CENTER:
            updateLEDs(0);
            if (rgbStep < 256) {
                analogWrite(RED_PIN, 255 - rgbStep);
                analogWrite(GREEN_PIN, rgbStep);
            } else if (rgbStep < 512) {
                analogWrite(GREEN_PIN, 511 - rgbStep);
                analogWrite(BLUE_PIN, rgbStep - 256);
            } else {
                analogWrite(BLUE_PIN, 767 - rgbStep);
                analogWrite(RED_PIN, rgbStep - 512);
            }
            rgbStep++;
            if (rgbStep >= 768) rgbStep = 0;

            if (position != 4) {
                state = STATE_BOUNCING;
                clearRGB();
            }
            break;

        case STATE_CELEBRATING:
            if ((celebrateStep / 100) % 2) {
                updateLEDs(0xFF);
            } else {
                updateLEDs(0);
            }
            celebrateStep++;
            if (celebrateStep >= 1000) {
                celebrateStep = 0;
                state = STATE_BOUNCING;
            }
            break;
    }
}
#include <Arduino.h>
#include <avr/wdt.h>
#include <EEPROM.h>

#define ACTIVE_TASK 1

const uint8_t LED1 = 2;
const uint8_t LED2 = 3;
const uint8_t LED3 = 4;
const uint8_t LED_SERV = 13;
const uint8_t BTN1 = 5;
const uint8_t BTN2 = 6;
const uint8_t BTN3 = 7;
const uint8_t POT = A0;
const uint8_t BUZZER = 9;

volatile bool led1State = false;
ISR(TIMER1_COMPA_vect) {
    led1State = !led1State;
    digitalWrite(LED1, led1State);
}

volatile unsigned long msCounter = 0;
ISR(TIMER1_COMPA_vect) {
    msCounter++;
}

volatile unsigned long pulseCount6 = 0;
ISR(TIMER1_OVF_vect) {
    pulseCount6++;
}

volatile unsigned long pulseCount8 = 0;
ISR(TIMER1_OVF_vect) {
    pulseCount8++;
}

volatile unsigned long riseTime = 0;
volatile unsigned long periodTime = 0;
volatile bool periodReady = false;
ISR(INT0_vect) {
    if (digitalRead(5) == HIGH) {
        riseTime = micros();
    } else {
        if (riseTime > 0) {
            periodTime = micros() - riseTime;
            periodReady = true;
            riseTime = 0;
        }
    }
}

void setup() {
    Serial.begin(9600);
    pinMode(LED1, OUTPUT);
    pinMode(LED2, OUTPUT);
    pinMode(LED3, OUTPUT);
    pinMode(LED_SERV, OUTPUT);
    pinMode(BTN1, INPUT_PULLUP);
    pinMode(BTN2, INPUT_PULLUP);
    pinMode(BTN3, INPUT_PULLUP);
    pinMode(BUZZER, OUTPUT);
    
    if (ACTIVE_TASK == 1) {
        TCCR1A = 0;
        TCCR1B = (1 << WGM12) | (1 << CS12);
        OCR1A = 62499;
        TIMSK1 = (1 << OCIE1A);
    }
    
    if (ACTIVE_TASK == 2) {
        TCCR1A = 0;
        TCCR1B = (1 << WGM12);
        OCR1A = 15624;
        TIMSK1 = (1 << OCIE1A);
    }
    
    if (ACTIVE_TASK == 3) {
        TCCR1A = 0;
        TCCR1B = (1 << WGM12) | (1 << CS11);
        OCR1A = 1999;
        TIMSK1 = (1 << OCIE1A);
        attachInterrupt(digitalPinToInterrupt(2), []() {
            static uint8_t state = 0;
            static bool btnPrev = HIGH;
            bool btnCurr = digitalRead(BTN1);
            if (btnPrev == HIGH && btnCurr == LOW) {
                if (state == 0) { state = 1; }
                else if (state == 1) { state = 2; }
                else if (state == 2) { state = 0; msCounter = 0; }
            }
            btnPrev = btnCurr;
        }, FALLING);
    }
    
    if (ACTIVE_TASK == 4) {
        TCCR1A = (1 << COM1A0);
        TCCR1B = (1 << WGM12) | (1 << CS10);
    }
    
    if (ACTIVE_TASK == 5) {
        TCCR1A = (1 << COM1A1) | (1 << WGM11);
        TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS10);
        ICR1 = 4095;
    }
    
    if (ACTIVE_TASK == 6) {
        TCCR1A = 0;
        TCCR1B = (1 << CS12) | (1 << CS11) | (1 << CS10);
        TIMSK1 = (1 << TOIE1);
    }
    
    if (ACTIVE_TASK == 7) {
        wdt_enable(WDTO_2S);
        uint16_t bootCount = EEPROM.read(0) | (EEPROM.read(1) << 8);
        bootCount++;
        EEPROM.write(0, bootCount & 0xFF);
        EEPROM.write(1, (bootCount >> 8) & 0xFF);
        Serial.print("Boot count: ");
        Serial.println(bootCount);
        attachInterrupt(digitalPinToInterrupt(2), []() {
            while(true) {}
        }, FALLING);
    }
    
    if (ACTIVE_TASK == 8) {
        TCCR1A = 0;
        TCCR1B = (1 << CS12) | (1 << CS11) | (1 << CS10);
        TIMSK1 = (1 << TOIE1);
        TCCR0A = (1 << WGM01);
        TCCR0B = (1 << CS01);
        OCR0A = 124;
        TIMSK0 = (1 << OCIE0A);
    }
    
    if (ACTIVE_TASK == 9) {
        TCCR1A = 0;
        TCCR1B = (1 << CS12) | (1 << CS11) | (1 << CS10);
        attachInterrupt(digitalPinToInterrupt(2), []() {}, CHANGE);
        EICRA = (1 << ISC00);
        EIMSK = (1 << INT0);
        TCCR0A = (1 << WGM01);
        TCCR0B = (1 << CS01);
        OCR0A = 124;
        TIMSK0 = (1 << OCIE0A);
    }
}

void task1() {
    static unsigned long startTime = 0;
    static unsigned long count = 0;
    static bool started = false;
    unsigned long now = millis();
    
    if (!started) {
        startTime = now;
        started = true;
    }
    
    if (now - startTime >= 60000) {
        noInterrupts();
        unsigned long c = count;
        interrupts();
        Serial.print("Count: ");
        Serial.print(c);
        Serial.print(" Error: ");
        Serial.println((int)c - 120);
        startTime = now;
        count = 0;
    }
    
    count++;
    delay(3000);
}

void task2() {
    static uint8_t prescalerIdx = 0;
    static unsigned long lastChange = 0;
    static unsigned long blinkStart = 0;
    static uint8_t blinkCount = 0;
    unsigned long now = millis();
    
    uint8_t prescalers[] = {1, 8, 64, 256, 1024};
    
    if (now - lastChange >= 20000) {
        lastChange = now;
        TCCR1B = (TCCR1B & 0xF8) | (prescalers[prescalerIdx] == 1 ? 1 : 
                                       prescalers[prescalerIdx] == 8 ? 2 :
                                       prescalers[prescalerIdx] == 64 ? 3 :
                                       prescalers[prescalerIdx] == 256 ? 4 : 5);
        Serial.print("Prescaler: ");
        Serial.println(prescalers[prescalerIdx]);
        prescalerIdx = (prescalerIdx + 1) % 5;
        blinkCount = 0;
        blinkStart = now;
    }
    
    if (led1State && blinkCount < 20) {
        blinkCount++;
        if (blinkCount == 20) {
            unsigned long elapsed = now - blinkStart;
            Serial.print("Period: ");
            Serial.println(elapsed / 20.0);
        }
    }
}

void task3() {
    enum State { STOPPED, RUNNING, PAUSED };
    static State state = STOPPED;
    static unsigned long lastDisplay = 0;
    unsigned long now = millis();
    
    static bool btnPrev = HIGH;
    bool btnCurr = digitalRead(BTN1);
    
    if (btnPrev == HIGH && btnCurr == LOW) {
        if (state == STOPPED) state = RUNNING;
        else if (state == RUNNING) state = PAUSED;
        else if (state == PAUSED) { state = RUNNING; msCounter = 0; }
    }
    btnPrev = btnCurr;
    
    if (state == RUNNING) {
        if (now - lastDisplay >= 100) {
            lastDisplay = now;
            noInterrupts();
            unsigned long ms = msCounter;
            interrupts();
            unsigned long mm = ms / 60000;
            unsigned long ss = (ms % 60000) / 1000;
            unsigned long mmm = ms % 1000;
            Serial.printf("%02lu:%02lu.%03lu\n", mm, ss, mmm);
        }
    }
}

void task4() {
    static unsigned long lastPrint = 0;
    unsigned long now = millis();
    
    int potVal = analogRead(POT);
    unsigned long freq = 100 + (potVal * 4900L / 1023);
    unsigned long ocr = 16000000 / (2 * freq) - 1;
    OCR1A = ocr;
    
    if (now - lastPrint >= 500) {
        lastPrint = now;
        Serial.print("Freq: ");
        Serial.println(freq);
    }
}

void task5() {
    static unsigned long lastPrint = 0;
    static uint16_t brightness = 0;
    static int8_t direction = 1;
    unsigned long now = millis();
    
    brightness += direction;
    if (brightness >= 4095) direction = -1;
    if (brightness == 0) direction = 1;
    
    OCR1A = brightness;
    analogWrite(LED2, brightness >> 4);
    
    if (now - lastPrint >= 500) {
        lastPrint = now;
        Serial.print("16-bit: ");
        Serial.print(brightness);
        Serial.print(" 8-bit: ");
        Serial.println(brightness >> 4);
    }
}

void task6() {
    static unsigned long lastSec = 0;
    unsigned long now = millis();
    
    if (now - lastSec >= 1000) {
        lastSec = now;
        noInterrupts();
        unsigned long cnt = TCNT1;
        unsigned long ovf = pulseCount6;
        TCNT1 = 0;
        pulseCount6 = 0;
        interrupts();
        
        unsigned long total = ovf * 65536 + cnt;
        Serial.println(total);
    }
}

void task7() {
    wdt_reset();
    digitalWrite(LED_SERV, !digitalRead(LED_SERV));
    delay(500);
}

ISR(TIMER0_COMPA_vect) {
    static unsigned long lastSec = 0;
    static uint8_t counter = 0;
    counter++;
    if (counter >= 62) {
        counter = 0;
        unsigned long now = millis();
        if (now - lastSec >= 1000) {
            lastSec = now;
            noInterrupts();
            unsigned long cnt = TCNT1;
            unsigned long ovf = pulseCount8;
            TCNT1 = 0;
            pulseCount8 = 0;
            interrupts();
            
            unsigned long total = ovf * 65536 + cnt;
            unsigned long rpm = total * 60;
            Serial.println(rpm);
        }
    }
}

void task8() {
    static unsigned long lastPrint = 0;
    unsigned long now = millis();
    
    if (now - lastPrint >= 1000) {
        lastPrint = now;
        unsigned long cycleStart = micros();
        delay(10);
        unsigned long cycleTime = micros() - cycleStart;
        Serial.print("Cycle time: ");
        Serial.println(cycleTime);
    }
}

ISR(TIMER0_COMPA_vect) {
    static unsigned long lastSec = 0;
    static uint8_t counter = 0;
    counter++;
    if (counter >= 62) {
        counter = 0;
        unsigned long now = millis();
        if (now - lastSec >= 1000) {
            lastSec = now;
            
            noInterrupts();
            unsigned long cnt = TCNT1;
            TCNT1 = 0;
            interrupts();
            
            unsigned long period = periodTime;
            periodReady = false;
            
            Serial.print("Count: ");
            Serial.print(cnt);
            if (period > 0) {
                unsigned long freq = 1000000 / period;
                Serial.print(" Period: ");
                Serial.println(freq);
            }
            Serial.println();
        }
    }
}

void task9() {
    static unsigned long lastPrint = 0;
    unsigned long now = millis();
    
    if (now - lastPrint >= 1000) {
        lastPrint = now;
        Serial.println("Task 9 running");
    }
}

void loop() {
    switch (ACTIVE_TASK) {
        case 1: task1(); break;
        case 2: task2(); break;
        case 3: task3(); break;
        case 4: task4(); break;
        case 5: task5(); break;
        case 6: task6(); break;
        case 7: task7(); break;
        case 8: task8(); break;
        case 9: task9(); break;
    }
}
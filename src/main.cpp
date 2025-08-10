#include <Arduino.h>

#include "MovingWindow.h"

#define LED 13
#define SIGNALPIN LED
#define N 128
#define Z 3.0
#define WARMUP_STEPS 32
#define POOLING_PERIOD_MS 100
//#define DEBUG

MovingWindow window(N);
bool lastState = false;
float min_t = 0, max_t = 0;

void set_thresholds() {
    float avg = window.average();
    float stddev = window.stddev();
    min_t = avg - Z * stddev;
    max_t = avg + Z * stddev;
}

void setup() {
    pinMode(SIGNALPIN, OUTPUT);
#if SIGNALPIN != LED
    pinMode(LED, OUTPUT);
#endif
    digitalWrite(LED, HIGH);

    // Warmup
    for (size_t i = 0; i < WARMUP_STEPS; i++) {
        int input = analogRead(A2);
        window.add(input);
        delay(POOLING_PERIOD_MS);
    }
    set_thresholds();

#ifdef DEBUG
    Serial.begin(9600);
    delay(500);
    float avg = window.average();
    float stddev = window.stddev();
    Serial.print("avg: ");
    Serial.println(avg);
    Serial.print("std: ");
    Serial.println(stddev);
    Serial.print("lower bound: ");
    Serial.println(min_t);
    Serial.print("upper bound: ");
    Serial.println(max_t);
    Serial.println("==================================================");
#endif
    digitalWrite(LED, LOW);
    delay(500);
}

void loop() {
    // Read the value into a variable
    int input = analogRead(A2);
    if (input > min_t && input < max_t) {
        // This keeps the window variation smooth
        window.add(input);
        set_thresholds();
    }
#ifdef DEBUG
    // print out the value of the pushbutton
    Serial.println(input);
#endif
    bool triggered = input < min_t;
    if (triggered != lastState) {
        lastState = triggered;
        digitalWrite(SIGNALPIN, triggered);
#if SIGNALPIN != LED
        digitalWrite(LED, triggered);
#endif
    }
    delay(POOLING_PERIOD_MS);
}

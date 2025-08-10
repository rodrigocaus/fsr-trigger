#include <stdint.h>
#include <math.h>

#ifndef MOVING_WINDOW_H
#define MOVING_WINDOW_H

class MovingWindow {
   public:
    uint16_t size;
    uint16_t len;

    MovingWindow(uint16_t size) {
        this->size = size;
        this->values = new uint32_t[size];
        this->len = 0;
        this->index = 0;
        this->sum = 0;
        this->sum_of_squares = 0;
    }

    ~MovingWindow() { delete[] values; }

    void add(uint32_t value) {
        if (this->len == this->size) {
            uint32_t old_value = this->values[this->index];
            this->sum -= old_value;
            this->sum_of_squares -= old_value * old_value;
        } else {
            this->len++;
        }
        this->values[this->index] = value;
        this->sum += value;
        this->sum_of_squares += value * value;
        this->index = (this->index + 1) % this->size;
    }

    float average() { return this->sum / this->len; }

    float stddev() {
        if (this->len < 2) {
            return 0.0;
        }
        float avg = this->average();
        float var = (this->sum_of_squares / this->len) - avg * avg;
        return sqrt(max(var, 0.0));
    }

   private:
    uint32_t *values;
    uint16_t index;
    float sum;
    float sum_of_squares;
};

#endif  // MOVING_WINDOW_H

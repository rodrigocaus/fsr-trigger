# FSR Trigger

This project implements a force-sensitive resistor (FSR) trigger using an Arduino. The main goal is to detect a significant drop in the FSR reading, indicating a "trigger" event, and activate a signal pin accordingly.

## `src/main.cpp`

This file contains the main Arduino sketch. It performs the following functions:

- **Initialization (`setup()`):**
    - Configures the signal pin as an output.
    - Performs a "warmup" phase where initial FSR readings are collected to populate the `MovingWindow`. This helps in establishing a baseline before active triggering begins.
    - Optionally, if `DEBUG` is defined, it initializes serial communication and prints the initial average and standard deviation of the FSR readings.
- **Main Loop (`loop()`):**
    - Continuously reads the analog value from the FSR connected to analog pin A2.
    - Adds the new reading to a `MovingWindow` object.
    - Calculates the moving average and standard deviation of the FSR readings.
    - Determines a dynamic `threshold` based on the average and standard deviation (`avg - Z * stddev`). The `Z` factor (defined as 3.0) controls the sensitivity of the trigger.
    - Compares the current FSR reading to the calculated `threshold`. If the reading falls below the threshold, it indicates a trigger event.
    - Toggles the `SIGNALPIN` (and optionally an `LED`) based on the trigger state.
    - Introduces a `POOLING_PERIOD_MS` delay to control the sampling rate.

## `lib/MovingWindow/MovingWindow.h`

This file defines the `MovingWindow` class, a utility for calculating the moving average and standard deviation of a stream of data.

- **`MovingWindow(uint16_t size)`:**
    - Constructor that initializes the window with a specified `size`. It allocates memory for storing the values.
- **`~MovingWindow()`:**
    - Destructor that frees the allocated memory.
- **`void add(uint32_t value)`:**
    - Adds a new value to the window.
    - If the window is full, it removes the oldest value before adding the new one, maintaining a fixed window size.
    - Updates the `sum` and `sum_of_squares` to efficiently calculate average and standard deviation
- **`float average()`:**
    - Calculates the moving average of the values in the window.
- **`float stddev()`:**
    - Calculates the standard deviation of the values in the window.

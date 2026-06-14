/*
  RotaryEncoder.h - Custom Rotary Encoder class for ESP32 Lens Encoder
  Wraps AiEsp32RotaryEncoder with calibration and NVS persistence.

  Required libraries (Arduino Library Manager):
    - "AiEsp32RotaryEncoder" (search: ESP32 rotary)
    - "Preferences" (built-in ESP32 core)
*/

#pragma once

#include "AiEsp32RotaryEncoder.h"
#include <Preferences.h>
#include "Arduino.h"

/* Steps per detent — used internally by the AiEsp32RotaryEncoder library */
#define ROTARY_ENCODER_STEPS 4

/* Default min/max raw encoder range before calibration */
#define ROTARY_ENCODER_MIN  -4096
#define ROTARY_ENCODER_MAX   4095

class RotaryEncoder : public AiEsp32RotaryEncoder {
private:
    long rotary_min       = ROTARY_ENCODER_MIN;
    long rotary_max       = ROTARY_ENCODER_MAX;
    bool rotary_calibrated = false;
    char *id;
    long  mappedValue;

    void save(void);
    void load(void);

public:
    RotaryEncoder(
        char    *id,
        uint8_t  encoderAPin,
        uint8_t  encoderBPin,
        int      encoderButtonPin,
        int      encoderVccPin,
        uint8_t  encoderSteps);

    /* Call once in Arduino setup() after setup(isrCallback) */
    void begin(void);

    /* Call every iteration of Arduino loop() */
    void loop(void);

    /* Triggered when encoder push-button is pressed — handles calibration */
    void onButtonClick(void);

    /* Returns the calibrated, mapped zoom/focus value (0 – ROTARY_ENCODER_MAX) */
    long getMappedValue(void);
};

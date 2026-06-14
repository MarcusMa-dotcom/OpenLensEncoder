#include "RotaryEncoder.h"

Preferences preferences;
#define DEFAULT_ROTARY_FLASH_VALUE -1

RotaryEncoder::RotaryEncoder(
    char    *id,
    uint8_t  encoderAPin,
    uint8_t  encoderBPin,
    int      encoderButtonPin,
    int      encoderVccPin,
    uint8_t  encoderSteps)
    : AiEsp32RotaryEncoder(encoderAPin, encoderBPin, encoderButtonPin, encoderVccPin, encoderSteps)
{
    this->id          = id;
    this->mappedValue = 0;
}

void RotaryEncoder::onButtonClick(void)
{
    Serial.print("Button pressed for Encoder:");
    Serial.print(id);
    Serial.println();

    if (!rotary_calibrated) {
        rotary_calibrated = true;
        long encoderValue = readEncoder();
        if (encoderValue < 0) {
            rotary_min = encoderValue;
            rotary_max = 0;
        } else {
            rotary_min = 0;
            rotary_max = encoderValue;
        }
        setBoundaries(rotary_min, rotary_max, false);
        save();
        Serial.print("rotary_min=");
        Serial.println(rotary_min);
        Serial.print("rotary_max=");
        Serial.println(rotary_max);
        Serial.print("Encoder ");
        Serial.print(id);
        Serial.println(" Calibrated");
    } else {
        Serial.print("Recalibrating encoder ");
        Serial.println(id);
        setBoundaries(ROTARY_ENCODER_MIN, ROTARY_ENCODER_MAX, false);
        setEncoderValue(0);
        rotary_calibrated = false;
    }
}

void RotaryEncoder::loop(void)
{
    if (encoderChanged())
    {
        Serial.print("Encoder ");
        Serial.print(id);
        Serial.print(" Value: ");
        long encoderValue = readEncoder();
        if (!rotary_calibrated) {
            Serial.print(encoderValue);
            Serial.println(" (Not calibrated)");
        } else {
            mappedValue = map(encoderValue, rotary_min, rotary_max, 0, ROTARY_ENCODER_MAX);
            if (rotary_min < 0)
                mappedValue = ROTARY_ENCODER_MAX - mappedValue;
            Serial.println(mappedValue);
        }
    }
    if (isEncoderButtonClicked())
    {
        onButtonClick();
    }
}

long RotaryEncoder::getMappedValue(void) {
    return mappedValue;
}

void RotaryEncoder::save(void) {
    preferences.begin(id, false);
    preferences.putLong("rotary_min", rotary_min);
    preferences.putLong("rotary_max", rotary_max);
    preferences.end();
    Serial.println("Configuration saved");
}

void RotaryEncoder::load(void) {
    preferences.begin(id, false);
    rotary_min = preferences.getLong("rotary_min", DEFAULT_ROTARY_FLASH_VALUE);
    rotary_max = preferences.getLong("rotary_max", DEFAULT_ROTARY_FLASH_VALUE);

    if ((rotary_min != DEFAULT_ROTARY_FLASH_VALUE) && (rotary_max != DEFAULT_ROTARY_FLASH_VALUE)) {
        rotary_calibrated = true;
    } else {
        rotary_calibrated = false;
    }

    Serial.print(id);
    Serial.print(":rotary_min:");
    Serial.print(rotary_min);
    Serial.print(",rotary_max:");
    Serial.print(rotary_max);

    if (rotary_calibrated) {
        Serial.println(":Using saved calibration");
    } else {
        Serial.println(":Calibration needed");
        rotary_min = ROTARY_ENCODER_MIN;
        rotary_max = ROTARY_ENCODER_MAX;
    }
    preferences.end();
}

void RotaryEncoder::begin(void) {
    AiEsp32RotaryEncoder::begin();
    load();
    setBoundaries(rotary_min, rotary_max, false);
}

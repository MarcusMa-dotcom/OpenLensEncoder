/*
  LensEncoder.ino — ESP32 Lens Encoder with FreeD Protocol
  =========================================================
  Reads Zoom and Focus positions from two incremental rotary encoders
  and transmits them as FreeD UDP packets to a graphics engine
  (Unreal Engine via Live Link, Aximmetry, Ross Voyager, Ventuz, etc.).

  Required libraries (Arduino IDE → Tools → Manage Libraries):
    1. Search "ESP32 rotary"    → install "AiEsp32RotaryEncoder"
    2. Search "Preferences"     → already included in ESP32 Arduino core

  Board: ESP32 Dev Module (or compatible)

  ── Wiring ──────────────────────────────────────────────────────────
  Encoder 1 — Zoom
    CLK  →  GPIO 21 (D21)
    DT   →  GPIO 22 (D22)
    SW   →  GPIO 23 (D23)   ← push-button for calibration
    VCC  →  3.3 V
    GND  →  GND

  Encoder 2 — Focus
    CLK  →  GPIO 16 (RX2)
    DT   →  GPIO 17 (TX2)
    SW   →  GPIO 18 (D18)   ← push-button for calibration
    VCC  →  GPIO 19 (D19)   ← or connect directly to 3.3 V and set VCC_PIN to -1
    GND  →  GND

  For safe GPIO choices see:
    https://randomnerdtutorials.com/esp32-pinout-reference-gpios/

  ── Calibration procedure ───────────────────────────────────────────
  1. Power on the ESP32. Encoders start uncalibrated.
  2. Turn the Zoom encoder to the MIN position of the lens.
  3. Press the Zoom encoder button once → the current raw value is
     saved as the minimum endpoint.
  4. Turn the Zoom encoder to the MAX position of the lens.
  5. Press the Zoom encoder button again → max endpoint saved.
  6. Repeat steps 2–5 for the Focus encoder.
  Calibration data is stored in NVS flash and survives reboots.
  Press the button a third time to reset and recalibrate.

  ── FreeD destination ───────────────────────────────────────────────
  Edit WIFI_SSID, WIFI_PASSWORD and FREED_DESTINATION_IP below.
  The graphics engine must listen on UDP port 1112 (DEFAULT_FREED_PORT).
  Comment out #define ENABLE_FREED_CLIENT to run in serial-debug mode
  without WiFi.
*/

#include "RotaryEncoder.h"
#include "FreeDClient.h"
#include <nvs_flash.h>

/* Comment out to disable FreeD transmission (useful for bench-testing) */
#define ENABLE_FREED_CLIENT

/* ── Network & FreeD configuration ─────────────────────────────── */
#define WIFI_SSID              "ssid"
#define WIFI_PASSWORD          "password"
#define FREED_DESTINATION_IP   "192.168.1.16"

/* ── GPIO pin definitions ───────────────────────────────────────── */
#define ROTARY_ENCODER_ZOOM_CLK_PIN   21
#define ROTARY_ENCODER_ZOOM_DT_PIN    22
#define ROTARY_ENCODER_ZOOM_SW_PIN    23
#define ROTARY_ENCODER_ZOOM_VCC_PIN   -1   // -1 = powered by 3.3 V rail

#define ROTARY_ENCODER_FOCUS_CLK_PIN  16
#define ROTARY_ENCODER_FOCUS_DT_PIN   17
#define ROTARY_ENCODER_FOCUS_SW_PIN   18
#define ROTARY_ENCODER_FOCUS_VCC_PIN  19   // set to -1 if wired to 3.3 V directly

/*
  Rotary acceleration (0–255).
  0 or 1 = disabled; higher values speed up value changes when turning fast.
  With the large encoder range (0–4095) keeping this at 0 gives linear response.
*/
#define ROTARY_ENCODER_ACCELERATION   0

/* ── Object instantiation ───────────────────────────────────────── */
RotaryEncoder rotaryEncoderZoom(
    "Zoom",
    ROTARY_ENCODER_ZOOM_CLK_PIN,
    ROTARY_ENCODER_ZOOM_DT_PIN,
    ROTARY_ENCODER_ZOOM_SW_PIN,
    ROTARY_ENCODER_ZOOM_VCC_PIN,
    ROTARY_ENCODER_STEPS);

RotaryEncoder rotaryEncoderFocus(
    "Focus",
    ROTARY_ENCODER_FOCUS_CLK_PIN,
    ROTARY_ENCODER_FOCUS_DT_PIN,
    ROTARY_ENCODER_FOCUS_SW_PIN,
    ROTARY_ENCODER_FOCUS_VCC_PIN,
    ROTARY_ENCODER_STEPS);

#ifdef ENABLE_FREED_CLIENT
FreeDClient freeDClient(WIFI_SSID, WIFI_PASSWORD, FREED_DESTINATION_IP, DEFAULT_FREED_PORT);
#endif

/* ── ISR callbacks (must reside in IRAM) ───────────────────────── */
void IRAM_ATTR readEncoderZoomISR()  { rotaryEncoderZoom.readEncoder_ISR();  }
void IRAM_ATTR readEncoderFocusISR() { rotaryEncoderFocus.readEncoder_ISR(); }

/* ── Arduino setup ──────────────────────────────────────────────── */
void setup()
{
    Serial.begin(115200);
    nvs_flash_init();

    rotaryEncoderZoom.begin();
    rotaryEncoderFocus.begin();

    rotaryEncoderZoom.setup(readEncoderZoomISR);
    rotaryEncoderFocus.setup(readEncoderFocusISR);

    rotaryEncoderZoom.setAcceleration(ROTARY_ENCODER_ACCELERATION);
    rotaryEncoderFocus.setAcceleration(ROTARY_ENCODER_ACCELERATION);

#ifdef ENABLE_FREED_CLIENT
    freeDClient.begin();
#endif

    Serial.println("Setup complete");
}

/* ── Arduino main loop ──────────────────────────────────────────── */
void loop()
{
    rotaryEncoderZoom.loop();
    rotaryEncoderFocus.loop();

#ifdef ENABLE_FREED_CLIENT
    freeDClient.sendPacket(
        rotaryEncoderZoom.getMappedValue(),
        rotaryEncoderFocus.getMappedValue());
#endif

    /* 40 ms ≈ 25 Hz — matches 1080/25i standard frame rate.
       For tighter sync with video frames, replace with an ISR
       triggered by a hardware sync signal (e.g. via TI LMH1981). */
    delay(40);
}

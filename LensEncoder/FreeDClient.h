/*
  FreeDClient.h - FreeD protocol UDP client for ESP32
  Transmits zoom and focus data to a graphics engine (e.g. Unreal Engine via Live Link).

  FreeD protocol reference:
    Vinten Radamec Free-d User Manual
    https://www.manualsdir.com/manuals/641433/vinten-radamec-free-d.html

  Packet structure (29 bytes, UDP):
    D1           Message type
    CA           Camera ID
    PH PM PL     Pan   (3 bytes, big-endian 24-bit signed)
    TH TM TL     Tilt  (3 bytes)
    RH RM RL     Roll  (3 bytes)
    XH XM XL     X Position (3 bytes)
    YH YM YL     Y Position (3 bytes)
    HH HM HL     Height / Z Position (3 bytes)
    ZH ZM ZL     Zoom  (3 bytes)
    FH FM FL     Focus (3 bytes)
    SH SL        Spare / User defined (16 bit)
    CK           Checksum (0x40 - sum of all preceding bytes, mod 256)
*/

#pragma once

#include "Arduino.h"
#include <WiFi.h>
#include <WiFiUdp.h>

#define DEFAULT_FREED_PORT 1112

class FreeDClient {
private:
    char    *ssid;
    char    *password;
    char    *udpDestAddress;
    int      udpPort;
    WiFiUDP  udp;

    uint8_t calculateChecksum(void);

public:
    FreeDClient(char *ssid, char *password, char *udpDestAddress, int udpPort = DEFAULT_FREED_PORT);

    /* Connect to WiFi and open local UDP port */
    void begin(void);

    /* Build and send one FreeD packet with the given zoom and focus values */
    void sendPacket(long zoom, long focus);
};

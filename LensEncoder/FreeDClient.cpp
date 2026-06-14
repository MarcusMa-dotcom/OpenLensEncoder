#include "Arduino.h"
#include <WiFi.h>
#include <WiFiUdp.h>
#include "FreeDClient.h"

#define FREED_MSG_SIZE  29
#define LOCAL_UDP_PORT  12001

uint8_t buffer[FREED_MSG_SIZE] __attribute__((packed, aligned(16)));

typedef struct __attribute__((packed, aligned(16))) {
    uint8_t msgTypeId;
    uint8_t cameraId;
    uint8_t pan[3];
    uint8_t tilt[3];
    uint8_t roll[3];
    uint8_t xPosition[3];
    uint8_t yPosition[3];
    uint8_t zPosition[3];
    uint8_t zoom[3];
    uint8_t focus[3];
    uint8_t reserved[2];
    uint8_t checksum;
} tFreeDPacket;

FreeDClient::FreeDClient(char *ssid, char *password, char *udpDestAddress, int udpPort) {
    this->ssid           = ssid;
    this->password       = password;
    this->udpDestAddress = udpDestAddress;
    this->udpPort        = udpPort;
}

void FreeDClient::begin(void) {
    WiFi.begin(ssid, password);
    Serial.print("Connecting to WiFi SSID: ");
    Serial.print(ssid);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
    }
    Serial.println("");
    Serial.print("Connected to ");
    Serial.println(ssid);
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    udp.begin(LOCAL_UDP_PORT);
}

uint8_t FreeDClient::calculateChecksum(void) {
    uint8_t checksum = 0x40;
    for (int i = 0; i < FREED_MSG_SIZE; i++) {
        checksum = checksum - buffer[i];
    }
    return checksum;
}

void FreeDClient::sendPacket(long zoom, long focus) {
    tFreeDPacket *pPkt = (tFreeDPacket *) &buffer[0];

    if (WiFi.status() != WL_CONNECTED) {
        return;
    }

    udp.beginPacket(udpDestAddress, udpPort);
    memset(buffer, 0, FREED_MSG_SIZE);

    pPkt->msgTypeId  = 0xD1;

    pPkt->zoom[0]    = (zoom  >> 16) & 0xff;
    pPkt->zoom[1]    = (zoom  >>  8) & 0xff;
    pPkt->zoom[2]    = (zoom)        & 0xff;

    pPkt->focus[0]   = (focus >> 16) & 0xff;
    pPkt->focus[1]   = (focus >>  8) & 0xff;
    pPkt->focus[2]   = (focus)       & 0xff;

    pPkt->checksum   = calculateChecksum();

    udp.write(buffer, FREED_MSG_SIZE);
    udp.endPacket();
}

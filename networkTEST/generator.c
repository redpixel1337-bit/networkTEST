#define _CRT_SECURE_NO_WARNINGS
#include "generator.h"
#include "analyzer.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

void InitGenerator() {
    srand((unsigned int)time(NULL));
}

// Helper to create a random string IP
void GenerateRandomIP(char* buffer) {
    sprintf(buffer, "%d.%d.%d.%d",
        rand() % 255, rand() % 255, rand() % 255, rand() % 255);
}

Packet GeneratePacket() {
    Packet p;

    // 1. Generate Source IP (Simulate local machine)
    sprintf(p.sourceIP, "192.168.1.105");

    // 2. Generate Destination IP
    // To make the simulation interesting, we force a 30% chance 
    // of hitting a social media IP.
    int chance = rand() % 100;

    if (chance < 10) {
        // Generate Facebook IP
        sprintf(p.destIP, "157.240.%d.%d", rand() % 255, rand() % 255);
    }
    else if (chance < 15) {
        // Generate Instagram IP
        sprintf(p.destIP, "185.60.%d.%d", rand() % 255, rand() % 255);
    }
    else if (chance < 20) {
        // Generate Twitter IP
        sprintf(p.destIP, "104.244.%d.%d", rand() % 255, rand() % 255);
    }
    else if (chance < 30) {
        // Generate TikTok IP
        sprintf(p.destIP, "161.117.%d.%d", rand() % 255, rand() % 255);
    }
    else {
        // Pure random (Other traffic)
        GenerateRandomIP(p.destIP);
    }

    // 3. Generate Port (Usually 443 for HTTPS)
    p.destPort = (rand() % 2 == 0) ? 443 : 80;

    // 4. Random Payload Size (50 bytes to 1500 bytes MTU)
    p.payloadSize = 50 + (rand() % 1450);

    // 5. TCP or UDP
    p.protocol = 6;

    return p;
}
#ifndef COMMON_H
#define COMMON_H

// Supported Platforms
typedef enum {
    PLATFORM_UNKNOWN,
    PLATFORM_FACEBOOK,
    PLATFORM_INSTAGRAM,
    PLATFORM_TWITTER, // X
    PLATFORM_TIKTOK
} PlatformType;

// Simplified Packet Structure
typedef struct {
    char sourceIP[16];
    char destIP[16];
    int destPort;
    int payloadSize; // In bytes
    int protocol;    // 6 for TCP, 17 for UDP
} Packet;

// Global Statistics Structure
typedef struct {
    unsigned long long totalPackets;
    unsigned long long socialMediaPackets;
    unsigned long long totalBytes;

    // Breakdown
    int countFacebook;
    int countInstagram;
    int countTwitter;
    int countTikTok;
} TrafficStats;

#endif
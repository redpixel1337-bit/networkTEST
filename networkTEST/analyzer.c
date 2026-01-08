#include "analyzer.h"
#include <string.h>
#include <stdio.h>

// Mock Database of known IP ranges (Prefixes)
// Real implementations would use CIDR masks/Radix trees.
PlatformType AnalyzePacket(const char* destIP) {
    // Facebook (Meta) often uses 157.240.x.x
    if (strncmp(destIP, "157.240.", 8) == 0) return PLATFORM_FACEBOOK;

    // Instagram (Meta) often shares ranges, but let's assign 185.60.x.x for simulation
    if (strncmp(destIP, "185.60.", 7) == 0) return PLATFORM_INSTAGRAM;

    // Twitter (X) often uses 104.244.x.x
    if (strncmp(destIP, "104.244.", 8) == 0) return PLATFORM_TWITTER;

    // TikTok (ByteDance) - simulating a range like 161.117.x.x
    if (strncmp(destIP, "161.117.", 8) == 0) return PLATFORM_TIKTOK;

    return PLATFORM_UNKNOWN;
}

const char* GetPlatformName(PlatformType type) {
    switch (type) {
    case PLATFORM_FACEBOOK: return "FACEBOOK";
    case PLATFORM_INSTAGRAM: return "INSTAGRAM";
    case PLATFORM_TWITTER: return "TWITTER (X)";
    case PLATFORM_TIKTOK: return "TIKTOK";
    default: return "OTHER";
    }
}
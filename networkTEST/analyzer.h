#ifndef ANALYZER_H
#define ANALYZER_H

#include "common.h"

// Function to determine platform based on Destination IP
PlatformType AnalyzePacket(const char* destIP);

// Helper to get string name of platform
const char* GetPlatformName(PlatformType type);

#endif
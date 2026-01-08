#ifndef GENERATOR_H
#define GENERATOR_H

#include "common.h"

// Initialize random seed
void InitGenerator();

// Simulates capturing a single packet from the network card
Packet GeneratePacket();

#endif
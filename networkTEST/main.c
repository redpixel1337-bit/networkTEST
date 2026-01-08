#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>   // For _kbhit() and _getch() on Windows
#include <windows.h> // For Sleep()
#include "common.h"
#include "analyzer.h"
#include "generator.h"

// Global stats object
TrafficStats stats = { 0 };

void ResetStats() {
    memset(&stats, 0, sizeof(TrafficStats));
}

void PrintSummary() {
    system("cls"); // Clear screen (Windows specific)
    printf("        SOCIAL MEDIA TRAFFIC REPORT               \n");
    printf(" Total Packets Scanned: %llu\n", stats.totalPackets);
    printf(" Total Data Processed : %llu bytes\n", stats.totalBytes);
    printf(" Social Media Hits    : %llu\n", stats.socialMediaPackets);

    printf(" BREAKDOWN:\n");
    printf(" [FACEBOOK]  : %d packets\n", stats.countFacebook);
    printf(" [INSTAGRAM] : %d packets\n", stats.countInstagram);
    printf(" [TWITTER]   : %d packets\n", stats.countTwitter);
    printf(" [TIKTOK]    : %d packets\n", stats.countTikTok);
    printf("==================================================\n");
    printf("\nPress any key to return to menu...");
    _getch();
}

void RunMonitoring() {
    printf("\nStarting Network Monitor... (Press 'Q' to stop)\n\n");
    printf("%-18s %-18s %-10s %-10s\n", "SOURCE", "DESTINATION", "SIZE", "DETECTED");
    printf("------------------------------------------------------------\n");

    int packetCount = 0;
    while (1) {
        // Check if user pressed 'Q' to quit
        if (_kbhit()) {
            char ch = _getch();
            if (ch == 'q' || ch == 'Q') break;
        }

        // 1. Simulate capture
        Packet p = GeneratePacket();

        // 2. Analyze
        PlatformType type = AnalyzePacket(p.destIP);

        // 3. Update Stats
        stats.totalPackets++;
        stats.totalBytes += p.payloadSize;

        if (type != PLATFORM_UNKNOWN) {
            stats.socialMediaPackets++;
            switch (type) {
            case PLATFORM_FACEBOOK: stats.countFacebook++; break;
            case PLATFORM_INSTAGRAM: stats.countInstagram++; break;
            case PLATFORM_TWITTER: stats.countTwitter++; break;
            case PLATFORM_TIKTOK: stats.countTikTok++; break;
            }

            // Print Alert to Console (Only print interesting packets to avoid spam)
            printf("%-18s %-18s %-6d B   [ %s ]\n",
                p.sourceIP, p.destIP, p.payloadSize, GetPlatformName(type));
        }

        // Simulate network latency (speed of capture)
        // Sleep 100ms
        Sleep(100);
    }
    printf("\nMonitoring stopped.\n");
    Sleep(1000);
}

int main() {
    InitGenerator();
    int choice = 0;

    while (1) {
        system("cls");
        printf("NETWORK TRAFFIC MONITOR V1.0\n");
        printf("1. Start Monitoring\n");
        printf("2. View Last Summary\n");
        printf("3. Reset Statistics\n");
        printf("4. Exit\n");
        printf("Select option: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            RunMonitoring();
            break;
        case 2:
            PrintSummary();
            break;
        case 3:
            ResetStats();
            printf("Statistics reset!\n");
            Sleep(1000);
            break;
        case 4:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid option.\n");
            Sleep(1000);
        }
    }
    return 0;
}
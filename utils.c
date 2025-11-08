#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gui.h"
#include "structs.h"

void displayWelcomeScreen() {
    clear();
    setColor(36);
    printf("\n\n");
    drawLine();
    printf("      WELCOME TO RAILWAY RESERVATION SYSTEM\n");
    drawLine();
    setColor(0);
    
    printf("\n");
    printf("         ===================================\n");
    printf("         |        SYSTEM FEATURES         |\n");
    printf("         ===================================\n");
    printf("         | • Train Search & Booking       |\n");
    printf("         | • Seat Availability Check      |\n");
    printf("         | • Online Ticket Reservation    |\n");
    printf("         | • Ticket Cancellation          |\n");
    printf("         | • Admin Management Panel       |\n");
    printf("         ===================================\n");
    printf("\n");
    
    setColor(33);
    printf("           Press Enter to continue...");
    setColor(0);
    getchar();
}

void initializeSystem() {
    // Create data directory if it doesn't exist
    #ifdef _WIN32
        system("mkdir data 2>nul");
    #else
        system("mkdir -p data 2>/dev/null");
    #endif
    
    // Initialize trains file with sample data if empty
    FILE *fp = fopen("data/trains.dat", "rb");
    if (!fp) {
        fp = fopen("data/trains.dat", "wb");
        if (fp) {
            // Add sample trains
            Train sampleTrains[3];
            
            // Train 1
            sampleTrains[0].trainID = 1001;
            strcpy(sampleTrains[0].trainName, "Rajdhani Express");
            strcpy(sampleTrains[0].source, "Delhi");
            strcpy(sampleTrains[0].destination, "Mumbai");
            strcpy(sampleTrains[0].time, "08:00");
            sampleTrains[0].totalSeats = 200;
            sampleTrains[0].availableSeats = 200;
            
            // Train 2
            sampleTrains[1].trainID = 1002;
            strcpy(sampleTrains[1].trainName, "Shatabdi Express");
            strcpy(sampleTrains[1].source, "Kolkata");
            strcpy(sampleTrains[1].destination, "Delhi");
            strcpy(sampleTrains[1].time, "14:30");
            sampleTrains[1].totalSeats = 150;
            sampleTrains[1].availableSeats = 150;
            
            // Train 3
            sampleTrains[2].trainID = 1003;
            strcpy(sampleTrains[2].trainName, "Duronto Express");
            strcpy(sampleTrains[2].source, "Chennai");
            strcpy(sampleTrains[2].destination, "Bangalore");
            strcpy(sampleTrains[2].time, "06:15");
            sampleTrains[2].totalSeats = 180;
            sampleTrains[2].availableSeats = 180;
            
            for (int i = 0; i < 3; i++) {
                fwrite(&sampleTrains[i], sizeof(Train), 1, fp);
            }
            fclose(fp);
        }
    } else {
        fclose(fp);
    }
    
    // Initialize reservations file
    fp = fopen("data/reservations.dat", "ab");
    if (fp) fclose(fp);
}
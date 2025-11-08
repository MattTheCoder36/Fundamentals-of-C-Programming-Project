#include <stdio.h>
#include <string.h>
#include "structs.h"
#include "gui.h"

void addTrain() {
    header("ADD NEW TRAIN");
    
    Train newTrain;
    
    // Get new train ID
    FILE *fp = fopen("data/trains.dat", "rb");
    newTrain.trainID = 1001;
    if (fp) {
        Train temp;
        while (fread(&temp, sizeof(Train), 1, fp)) {
            if (temp.trainID >= newTrain.trainID) {
                newTrain.trainID = temp.trainID + 1;
            }
        }
        fclose(fp);
    }
    
    printf("Train ID (Auto): %d\n", newTrain.trainID);
    printf("Enter Train Name: ");
    scanf(" %[^\n]", newTrain.trainName);
    printf("Enter Source Station: ");
    scanf(" %[^\n]", newTrain.source);
    printf("Enter Destination Station: ");
    scanf(" %[^\n]", newTrain.destination);
    printf("Enter Departure Time (HH:MM): ");
    scanf("%s", newTrain.time);
    printf("Enter Total Seats: ");
    scanf("%d", &newTrain.totalSeats);
    newTrain.availableSeats = newTrain.totalSeats;
    
    // Save to file
    fp = fopen("data/trains.dat", "ab");
    if (!fp) {
        printf("Error opening file!\n");
        printf("Press Enter to continue...");
        getchar(); getchar();
        return;
    }
    
    fwrite(&newTrain, sizeof(Train), 1, fp);
    fclose(fp);
    
    setColor(32);
    printf("\n✓ Train added successfully!\n");
    setColor(0);
    printf("Press Enter to continue...");
    getchar(); getchar();
}

void viewAllTrains() {
    header("ALL TRAINS");
    
    FILE *fp = fopen("data/trains.dat", "rb");
    Train t;

    if (!fp) {
        printf("No train data found.\n");
        printf("Press Enter to continue...");
        getchar(); getchar();
        return;
    }

    printf("%-8s %-25s %-15s %-15s %-8s %-6s\n", 
           "ID", "Name", "Source", "Destination", "Time", "Seats");
    drawLine();
    
    int found = 0;
    while (fread(&t, sizeof(Train), 1, fp)) {
        printf("%-8d %-25s %-15s %-15s %-8s %-6d\n",
               t.trainID, t.trainName, t.source, t.destination, 
               t.time, t.availableSeats);
        found = 1;
    }

    fclose(fp);
    
    if (!found) {
        printf("No trains available.\n");
    }
    
    printf("\nPress Enter to continue...");
    getchar(); getchar();
}

void searchTrains() {
    header("SEARCH TRAINS");
    
    char source[30], dest[30];
    printf("Enter Source Station: ");
    scanf(" %[^\n]", source);
    printf("Enter Destination Station: ");
    scanf(" %[^\n]", dest);
    
    FILE *fp = fopen("data/trains.dat", "rb");
    if (!fp) {
        printf("No train data found.\n");
        printf("Press Enter to continue...");
        getchar(); getchar();
        return;
    }
    
    Train t;
    int found = 0;
    
    printf("\n%-8s %-25s %-15s %-15s %-8s %-6s\n", 
           "ID", "Name", "Source", "Destination", "Time", "Seats");
    drawLine();
    
    while (fread(&t, sizeof(Train), 1, fp)) {
        if (strcmp(t.source, source) == 0 && 
            strcmp(t.destination, dest) == 0) {
            printf("%-8d %-25s %-15s %-15s %-8s %-6d\n",
                   t.trainID, t.trainName, t.source, t.destination, 
                   t.time, t.availableSeats);
            found = 1;
        }
    }
    
    fclose(fp);
    
    if (!found) {
        printf("No trains found for this route.\n");
    }
    
    printf("\nPress Enter to continue...");
    getchar(); getchar();
}

void editTrain() {
    header("EDIT TRAIN");
    
    int trainID;
    printf("Enter Train ID to edit: ");
    scanf("%d", &trainID);
    
    FILE *fp = fopen("data/trains.dat", "rb");
    FILE *temp = fopen("data/trains_temp.dat", "wb");
    
    if (!fp) {
        printf("No train data found.\n");
        printf("Press Enter to continue...");
        getchar(); getchar();
        return;
    }
    
    Train t;
    int found = 0;
    
    while (fread(&t, sizeof(Train), 1, fp)) {
        if (t.trainID == trainID) {
            found = 1;
            printf("\nCurrent Details:\n");
            printf("Name: %s\n", t.trainName);
            printf("Source: %s\n", t.source);
            printf("Destination: %s\n", t.destination);
            printf("Time: %s\n", t.time);
            printf("Total Seats: %d\n", t.totalSeats);
            
            printf("\nEnter New Details:\n");
            printf("Train Name: ");
            scanf(" %[^\n]", t.trainName);
            printf("Source: ");
            scanf(" %[^\n]", t.source);
            printf("Destination: ");
            scanf(" %[^\n]", t.destination);
            printf("Time: ");
            scanf("%s", t.time);
            printf("Total Seats: ");
            scanf("%d", &t.totalSeats);
        }
        fwrite(&t, sizeof(Train), 1, temp);
    }
    
    fclose(fp);
    fclose(temp);
    
    remove("data/trains.dat");
    rename("data/trains_temp.dat", "data/trains.dat");
    
    if (found) {
        setColor(32);
        printf("\n✓ Train updated successfully!\n");
        setColor(0);
    } else {
        printf("\nTrain ID not found!\n");
    }
    
    printf("Press Enter to continue...");
    getchar(); getchar();
}

void deleteTrain() {
    header("DELETE TRAIN");
    
    int trainID;
    printf("Enter Train ID to delete: ");
    scanf("%d", &trainID);
    
    FILE *fp = fopen("data/trains.dat", "rb");
    FILE *temp = fopen("data/trains_temp.dat", "wb");
    
    if (!fp) {
        printf("No train data found.\n");
        printf("Press Enter to continue...");
        getchar(); getchar();
        return;
    }
    
    Train t;
    int found = 0;
    
    while (fread(&t, sizeof(Train), 1, fp)) {
        if (t.trainID == trainID) {
            found = 1;
            printf("Train '%s' will be deleted.\n", t.trainName);
        } else {
            fwrite(&t, sizeof(Train), 1, temp);
        }
    }
    
    fclose(fp);
    fclose(temp);
    
    remove("data/trains.dat");
    rename("data/trains_temp.dat", "data/trains.dat");
    
    if (found) {
        setColor(32);
        printf("\n✓ Train deleted successfully!\n");
        setColor(0);
    } else {
        printf("\nTrain ID not found!\n");
    }
    
    printf("Press Enter to continue...");
    getchar(); getchar();
}
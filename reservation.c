#include <stdio.h>
#include <string.h>
#include <time.h>
#include "structs.h"
#include "gui.h"

int generateTicketID() {
    FILE *fp = fopen("data/reservations.dat", "rb");
    int maxID = 5000;
    
    if (fp) {
        Reservation temp;
        while (fread(&temp, sizeof(Reservation), 1, fp)) {
            if (temp.ticketID > maxID) {
                maxID = temp.ticketID;
            }
        }
        fclose(fp);
    }
    
    return maxID + 1;
}

int getNextSeatNumber(int trainID) {
    FILE *fp = fopen("data/reservations.dat", "rb");
    int maxSeat = 0;
    
    if (fp) {
        Reservation temp;
        while (fread(&temp, sizeof(Reservation), 1, fp)) {
            if (temp.trainID == trainID && temp.seatNo > maxSeat) {
                maxSeat = temp.seatNo;
            }
        }
        fclose(fp);
    }
    
    return maxSeat + 1;
}

void updateTrainSeats(int trainID, int increment) {
    FILE *fp = fopen("data/trains.dat", "rb");
    FILE *temp = fopen("data/trains_temp.dat", "wb");
    
    if (!fp) return;
    
    Train t;
    while (fread(&t, sizeof(Train), 1, fp)) {
        if (t.trainID == trainID) {
            t.availableSeats += increment;
        }
        fwrite(&t, sizeof(Train), 1, temp);
    }
    
    fclose(fp);
    fclose(temp);
    
    remove("data/trains.dat");
    rename("data/trains_temp.dat", "data/trains.dat");
}

void bookTicket() {
    header("BOOK TICKET");
    
    int trainID;
    printf("Enter Train ID: ");
    scanf("%d", &trainID);
    
    // Check if train exists and has seats
    FILE *fp = fopen("data/trains.dat", "rb");
    if (!fp) {
        printf("No train data found.\n");
        printf("Press Enter to continue...");
        getchar(); getchar();
        return;
    }
    
    Train train;
    int trainFound = 0;
    
    while (fread(&train, sizeof(Train), 1, fp)) {
        if (train.trainID == trainID) {
            trainFound = 1;
            break;
        }
    }
    fclose(fp);
    
    if (!trainFound) {
        setColor(31);
        printf("\n✗ Train not found!\n");
        setColor(0);
        printf("Press Enter to continue...");
        getchar(); getchar();
        return;
    }
    
    printf("\nTrain: %s\n", train.trainName);
    printf("Route: %s → %s\n", train.source, train.destination);
    printf("Time: %s\n", train.time);
    printf("Available Seats: %d\n", train.availableSeats);
    
    if (train.availableSeats <= 0) {
        setColor(31);
        printf("\n✗ No seats available!\n");
        setColor(0);
        printf("Press Enter to continue...");
        getchar(); getchar();
        return;
    }
    
    // Create reservation
    Reservation booking;
    booking.ticketID = generateTicketID();
    booking.trainID = trainID;
    booking.seatNo = getNextSeatNumber(trainID);
    
    printf("\nEnter Passenger Name: ");
    scanf(" %[^\n]", booking.passengerName);
    printf("Enter Age: ");
    scanf("%d", &booking.age);
    
    // Save reservation
    fp = fopen("data/reservations.dat", "ab");
    if (!fp) {
        printf("Error saving reservation!\n");
        printf("Press Enter to continue...");
        getchar(); getchar();
        return;
    }
    
    fwrite(&booking, sizeof(Reservation), 1, fp);
    fclose(fp);
    
    // Update available seats
    updateTrainSeats(trainID, -1);
    
    setColor(32);
    printf("\n✓ Ticket Booked Successfully!\n");
    setColor(0);
    drawLine();
    printf("TICKET ID: %d\n", booking.ticketID);
    printf("Passenger: %s\n", booking.passengerName);
    printf("Age: %d\n", booking.age);
    printf("Train: %s\n", train.trainName);
    printf("Seat Number: %d\n", booking.seatNo);
    printf("Route: %s → %s\n", train.source, train.destination);
    printf("Time: %s\n", train.time);
    drawLine();
    
    printf("\nPress Enter to continue...");
    getchar(); getchar();
}

void cancelTicket() {
    header("CANCEL TICKET");
    
    int ticketID;
    printf("Enter Ticket ID to cancel: ");
    scanf("%d", &ticketID);
    
    FILE *fp = fopen("data/reservations.dat", "rb");
    FILE *temp = fopen("data/reservations_temp.dat", "wb");
    
    if (!fp) {
        printf("No reservation data found.\n");
        printf("Press Enter to continue...");
        getchar(); getchar();
        return;
    }
    
    Reservation r;
    int found = 0;
    int trainID = 0;
    
    while (fread(&r, sizeof(Reservation), 1, fp)) {
        if (r.ticketID == ticketID) {
            found = 1;
            trainID = r.trainID;
            printf("\nTicket Details:\n");
            printf("Passenger: %s\n", r.passengerName);
            printf("Train ID: %d\n", r.trainID);
            printf("Seat: %d\n", r.seatNo);
        } else {
            fwrite(&r, sizeof(Reservation), 1, temp);
        }
    }
    
    fclose(fp);
    fclose(temp);
    
    remove("data/reservations.dat");
    rename("data/reservations_temp.dat", "data/reservations.dat");
    
    if (found) {
        // Update available seats
        updateTrainSeats(trainID, 1);
        
        setColor(32);
        printf("\n✓ Ticket cancelled successfully!\n");
        printf("Refund will be processed.\n");
        setColor(0);
    } else {
        setColor(31);
        printf("\n✗ Ticket ID not found!\n");
        setColor(0);
    }
    
    printf("Press Enter to continue...");
    getchar(); getchar();
}

void viewMyTickets() {
    header("MY TICKETS");
    
    char name[50];
    printf("Enter your name: ");
    scanf(" %[^\n]", name);
    
    FILE *fp = fopen("data/reservations.dat", "rb");
    if (!fp) {
        printf("No reservations found.\n");
        printf("Press Enter to continue...");
        getchar(); getchar();
        return;
    }
    
    Reservation r;
    int found = 0;
    
    printf("\n%-8s %-20s %-8s %-8s %-6s\n", 
           "Ticket", "Passenger", "Train", "Seat", "Age");
    drawLine();
    
    while (fread(&r, sizeof(Reservation), 1, fp)) {
        if (strcmp(r.passengerName, name) == 0) {
            printf("%-8d %-20s %-8d %-8d %-6d\n",
                   r.ticketID, r.passengerName, r.trainID, r.seatNo, r.age);
            found = 1;
        }
    }
    
    fclose(fp);
    
    if (!found) {
        printf("No tickets found for this passenger.\n");
    }
    
    printf("\nPress Enter to continue...");
    getchar(); getchar();
}

void viewAllReservations() {
    header("ALL RESERVATIONS");
    
    FILE *fp = fopen("data/reservations.dat", "rb");
    if (!fp) {
        printf("No reservations found.\n");
        printf("Press Enter to continue...");
        getchar(); getchar();
        return;
    }
    
    Reservation r;
    int count = 0;
    
    printf("%-8s %-20s %-8s %-8s %-6s\n", 
           "Ticket", "Passenger", "Train", "Seat", "Age");
    drawLine();
    
    while (fread(&r, sizeof(Reservation), 1, fp)) {
        printf("%-8d %-20s %-8d %-8d %-6d\n",
               r.ticketID, r.passengerName, r.trainID, r.seatNo, r.age);
        count++;
    }
    
    fclose(fp);
    
    printf("\nTotal Reservations: %d\n", count);
    printf("Press Enter to continue...");
    getchar(); getchar();
}
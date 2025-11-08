#ifndef STRUCTS_H
#define STRUCTS_H

typedef struct {
    int trainID;
    char trainName[50];
    char source[30];
    char destination[30];
    char time[20];
    int totalSeats;
    int availableSeats;
} Train;

typedef struct {
    int ticketID;
    int trainID;
    char passengerName[50];
    int age;
    int seatNo;
} Reservation;

#endif

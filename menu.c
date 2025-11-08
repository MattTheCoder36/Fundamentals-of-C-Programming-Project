#include <stdio.h>
#include "menu.h"
#include "gui.h"
#include "train.h"
#include "reservation.h"
#include "utils.h"

void mainMenu() {
    int choice;
    
    // Welcome Screen
    displayWelcomeScreen();

    while(1) {
        header("RAILWAY RESERVATION SYSTEM - MAIN MENU");
        
        printf("1. User Menu\n");
        printf("2. Admin Menu\n");
        printf("3. Exit\n");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                userMenu();
                break;
            case 2:
                adminMenu();
                break;
            case 3:
                printf("Thank you for using Railway Reservation System!\n");
                return;
            default:
                setColor(31);
                printf("Invalid choice!\n");
                setColor(0);
                printf("Press Enter to continue...");
                getchar(); getchar();
        }
    }
}

void userMenu() {
    int choice;
    
    while(1) {
        header("USER MENU");
        printf("1. Search Trains\n");
        printf("2. View All Trains\n");
        printf("3. Book Ticket\n");
        printf("4. Cancel Ticket\n");
        printf("5. View My Tickets\n");
        printf("6. Back to Main Menu\n");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                searchTrains();
                break;
            case 2:
                viewAllTrains();
                break;
            case 3:
                bookTicket();
                break;
            case 4:
                cancelTicket();
                break;
            case 5:
                viewMyTickets();
                break;
            case 6:
                return;
            default:
                setColor(31);
                printf("Invalid choice!\n");
                setColor(0);
                printf("Press Enter to continue...");
                getchar(); getchar();
        }
    }
}

void adminMenu() {
    int choice;
    
    while(1) {
        header("ADMIN MENU");
        printf("1. Add Train\n");
        printf("2. View All Trains\n");
        printf("3. Edit Train\n");
        printf("4. Delete Train\n");
        printf("5. View All Reservations\n");
        printf("6. Search Trains\n");
        printf("7. Back to Main Menu\n");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addTrain();
                break;
            case 2:
                viewAllTrains();
                break;
            case 3:
                editTrain();
                break;
            case 4:
                deleteTrain();
                break;
            case 5:
                viewAllReservations();
                break;
            case 6:
                searchTrains();
                break;
            case 7:
                return;
            default:
                setColor(31);
                printf("Invalid choice!\n");
                setColor(0);
                printf("Press Enter to continue...");
                getchar(); getchar();
        }
    }
}
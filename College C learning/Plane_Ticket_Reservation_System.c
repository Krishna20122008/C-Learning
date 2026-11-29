#include <stdio.h>
#include <string.h>

#define MAX_BOOKINGS 50
#define RESCHEDULE_FEE 1500.0
#define DATA_FILE "FlightBookings.txt"

struct FlightBooking {
    int pnr;
    char passengerName[50];
    char route[35];
    char seatClass[15];     
    char travelDate[15];    //DD-MM-YYYY
    double baseFare;
    double rescheduleFee;
    int status;             //1 is confirm, 0 is cancel
};


int loadBookingsFromFile(const char *filename, struct FlightBooking bookings[], int maxCount) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0;
    }

    int count = 0;
    while (count < maxCount &&
           fscanf(fp, "%d|%49[^|]|%34[^|]|%14[^|]|%14[^|]|%lf|%lf|%d\n",
                  &bookings[count].pnr,
                  bookings[count].passengerName,
                  bookings[count].route,
                  bookings[count].seatClass,
                  bookings[count].travelDate,
                  &bookings[count].baseFare,
                  &bookings[count].rescheduleFee,
                  &bookings[count].status) == 8) {
        count++;
    }

    fclose(fp);
    return count;
}

void saveAllBookingsToFile(const char *filename, const struct FlightBooking bookings[], int count) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("[Error] Unable to save records to %s.\n", filename);
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%s|%s|%.2lf|%.2lf|%d\n",
                bookings[i].pnr,
                bookings[i].passengerName,
                bookings[i].route,
                bookings[i].seatClass,
                bookings[i].travelDate,
                bookings[i].baseFare,
                bookings[i].rescheduleFee,
                bookings[i].status);
    }

    fclose(fp);
}

double calculateBaseFare(int routeChoice, int classChoice) {
    if (routeChoice == 1) {         // Ahmedabad -> Mumbai
        return (classChoice == 2) ? 7000.0 : 3500.0;
    } else if (routeChoice == 2) {  // Ahmedabad -> Delhi
        return (classChoice == 2) ? 9500.0 : 4800.0;
    } else {                        // Ahmedabad -> Bengaluru
        return (classChoice == 2) ? 12000.0 : 6200.0;
    }
}

struct FlightBooking* findBookingByPNR(struct FlightBooking bookings[], int count, int pnr) {
    for (int i = 0; i < count; i++) {
        if (bookings[i].pnr == pnr) {
            return &bookings[i];
        }
    }
    return NULL;
}

void bookNewFlight(struct FlightBooking bookings[], int *count, const char *filename) {
    if (*count >= MAX_BOOKINGS) {
        printf("Maximum booking capacity reached.\n");
        return;
    }

    struct FlightBooking newBooking;
    newBooking.pnr = (*count == 0) ? 5001 : (bookings[*count - 1].pnr + 1);
    newBooking.rescheduleFee = 0.0;
    newBooking.status = 1;  

    printf("\n--- Book New Flight Ticket ---\n");
    printf("Generated PNR Number     : %d\n", newBooking.pnr);
    printf("Enter Passenger Full Name: ");
    scanf(" %49[^\n]", newBooking.passengerName);

    int routeChoice;
    printf("\nSelect Flight Route:\n");
    printf("  1. Ahmedabad -> Mumbai    (Economy: Rs. 3,500 | Business: Rs. 7,000)\n");
    printf("  2. Ahmedabad -> Delhi     (Economy: Rs. 4,800 | Business: Rs. 9,500)\n");
    printf("  3. Ahmedabad -> Bengaluru (Economy: Rs. 6,200 | Business: Rs. 12,000)\n");
    printf("Enter route choice (1-3): ");
    scanf("%d", &routeChoice);

    if (routeChoice == 1) {
        strcpy(newBooking.route, "Ahmedabad -> Mumbai");
    } else if (routeChoice == 2) {
        strcpy(newBooking.route, "Ahmedabad -> Delhi");
    } else if (routeChoice == 3) {
        strcpy(newBooking.route, "Ahmedabad -> Bengaluru");
    } else {
        printf("Invalid route selected. Booking cancelled.\n");
        return;
    }

    int classChoice;
    printf("Select Cabin Class (1 = Economy, 2 = Business): ");
    scanf("%d", &classChoice);
    if (classChoice == 2) {
        strcpy(newBooking.seatClass, "Business");
    } else {
        classChoice = 1;
        strcpy(newBooking.seatClass, "Economy");
    }

    printf("Enter Travel Date (DD-MM-YYYY): ");
    scanf(" %14s", newBooking.travelDate);

    newBooking.baseFare = calculateBaseFare(routeChoice, classChoice);

    bookings[*count] = newBooking;
    (*count)++;

    saveAllBookingsToFile(filename, bookings, *count);

    printf("\n[Success] Ticket Booked! PNR: %d | Passenger: %s\n",
           newBooking.pnr, newBooking.passengerName);
    printf("          Route: %s (%s) | Date: %s | Fare: Rs. %.2lf\n",
           newBooking.route, newBooking.seatClass, newBooking.travelDate, newBooking.baseFare);
}

void rescheduleFlight(struct FlightBooking *booking) {
    if (booking->status == 0) {
        printf("Cannot reschedule PNR %d because this ticket is already CANCELLED.\n", booking->pnr);
        return;
    }

    int shiftType;
    char newDate[15];

    printf("\n--- Postpone / Prepone Flight (PNR: %d) ---\n", booking->pnr);
    printf("Passenger Name       : %s\n", booking->passengerName);
    printf("Flight Route         : %s (%s)\n", booking->route, booking->seatClass);
    printf("Current Travel Date  : %s\n", booking->travelDate);
    printf("Rescheduling Fee     : Rs. %.2lf\n", RESCHEDULE_FEE);
    printf("Select Action (1 = Postpone to Later Date, 2 = Prepone to Earlier Date): ");
    scanf("%d", &shiftType);

    printf("Enter New Travel Date (DD-MM-YYYY): ");
    scanf(" %14s", newDate);

    strcpy(booking->travelDate, newDate);
    booking->rescheduleFee += RESCHEDULE_FEE;

    double totalPaid = booking->baseFare + booking->rescheduleFee;
    printf("\n[Success] Flight %s to %s!\n", (shiftType == 2) ? "Preponed" : "Postponed", booking->travelDate);
    printf("          Rescheduling Fee Added : Rs. %.2lf\n", RESCHEDULE_FEE);
    printf("          Updated Total Fare     : Rs. %.2lf\n", totalPaid);
}

void cancelFlight(struct FlightBooking *booking) {
    if (booking->status == 0) {
        printf("Ticket PNR %d is already cancelled.\n", booking->pnr);
        return;
    }

    booking->status = 0; 
    printf("\n[Cancelled] PNR %d (%s | %s on %s) has been marked CANCELLED.\nThe Ticket amount will be deposited into your account within 24 hours!\n", booking->pnr, booking->passengerName, booking->route, booking->travelDate);
}

void printBoardingPass(const struct FlightBooking *b) {
    double totalFare = b->baseFare + b->rescheduleFee;
    printf("\n==================================================================\n");
    printf("                   E-TICKET & BOARDING SUMMARY                    \n");
    printf("==================================================================\n");
    printf("PNR Number        : %d\n", b->pnr);
    printf("Passenger Name    : %s\n", b->passengerName);
    printf("Flight Route      : %s\n", b->route);
    printf("Cabin Class       : %s\n", b->seatClass);
    printf("Travel Date       : %s\n", b->travelDate);
    printf("Booking Status    : %s\n", (b->status == 1) ? "CONFIRMED" : "CANCELLED");
    printf("------------------------------------------------------------------\n");
    printf("Base Ticket Fare  : Rs. %.2lf\n", b->baseFare);
    printf("Rescheduling Fees : Rs. %.2lf\n", b->rescheduleFee);
    printf("Total Fare Paid   : Rs. %.2lf\n", totalFare);
    printf("==================================================================\n");
}

void displayAllBookings(const struct FlightBooking bookings[], int count) {
    double totalRevenue = 0.0;
    int confirmedCount = 0;

    printf("\n======================================================================================\n");
    printf("                            ALL FLIGHT RESERVATIONS SUMMARY                           \n");
    printf("======================================================================================\n");
    printf("%-6s | %-18s | %-22s | %-8s | %-10s | %-10s | %-9s\n",
           "PNR", "Passenger", "Route", "Class", "Date", "Total(Rs.)", "Status");
    printf("--------------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        double total = bookings[i].baseFare + bookings[i].rescheduleFee;
        printf("%-6d | %-18s | %-22s | %-8s | %-10s | %10.2lf | %-9s\n",
               bookings[i].pnr,
               bookings[i].passengerName,
               bookings[i].route,
               bookings[i].seatClass,
               bookings[i].travelDate,
               total,
               (bookings[i].status == 1) ? "CONFIRMED" : "CANCELLED");

        if (bookings[i].status == 1) {
            totalRevenue += total;
            confirmedCount++;
        }
    }

    printf("--------------------------------------------------------------------------------------\n");
    printf("Total Records: %d | Confirmed Flights: %d | Total Active Revenue: Rs. %.2lf\n",
           count, confirmedCount, totalRevenue);
    printf("======================================================================================\n");
}

int main() {
    struct FlightBooking bookings[MAX_BOOKINGS];
    int bookingCount = loadBookingsFromFile("FlightBookings.txt", bookings, MAX_BOOKINGS);

    int choice;
    printf("==================================================================\n");
    printf("         AIRLINE FLIGHT TICKET BOOKING & RESCHEDULING SYSTEM      \n");
    printf("==================================================================\n");
    printf("Loaded %d flight reservations from '%s'.\n", bookingCount, DATA_FILE);

    do {
        printf("\n--------------------------- MAIN MENU ----------------------------\n");
        printf("1. Book New Flight Ticket (Choose Route, Class & Date)\n");
        printf("2. View All Flight Bookings\n");
        printf("3. Search Ticket by PNR (View E-Ticket)\n");
        printf("4. Postpone / Prepone Flight (Reschedule Date for Rs. 1,500 Fee)\n");
        printf("5. Cancel Flight Ticket\n");
        printf("6. Exit System\n");
        printf("Enter your choice (1-6): ");
        scanf("%d", &choice);

        if (choice == 1) {
            bookNewFlight(bookings, &bookingCount, DATA_FILE);

        } else if (choice == 2) {
            displayAllBookings(bookings, bookingCount);

        } else if (choice == 3) {
            int pnr;
            printf("\nEnter PNR Number to Search: ");
            scanf("%d", &pnr);

            struct FlightBooking *found = findBookingByPNR(bookings, bookingCount, pnr);
            if (found != NULL) {
                printBoardingPass(found);
            } else {
                printf("[!] No flight reservation found with PNR %d.\n", pnr);
            }

        } else if (choice == 4) {
            int pnr;
            printf("\nEnter PNR Number to Postpone/Prepone: ");
            scanf("%d", &pnr);

            struct FlightBooking *found = findBookingByPNR(bookings, bookingCount, pnr);
            if (found != NULL) {
                rescheduleFlight(found);
                saveAllBookingsToFile(DATA_FILE, bookings, bookingCount);
            } else {
                printf("No flight reservation found with PNR %d.\n", pnr);
            }

        } else if (choice == 5) {
            int pnr;
            printf("\nEnter PNR Number to Cancel: ");
            scanf("%d", &pnr);

            struct FlightBooking *found = findBookingByPNR(bookings, bookingCount, pnr);
            if (found != NULL) {
                cancelFlight(found);
                saveAllBookingsToFile(DATA_FILE, bookings, bookingCount);
            } else {
                printf("No flight reservation found with PNR %d.\n", pnr);
            }

        } else if (choice == 6) {
            printf("\nAll flight bookings saved to '%s'. Have a safe journey!\n", DATA_FILE);

        } else {
            printf("\nInvalid choice. Please enter a number between 1 and 6.\n");
        }

    } while (choice != 6);
}
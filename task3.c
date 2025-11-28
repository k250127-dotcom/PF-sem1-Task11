#include <stdio.h>
#include <string.h>

struct Flight {
    int number;
    char departure[50];
    char destination[50];
    char date[20];
    int seats;
};

void bookSeat(struct Flight *f) {
    if (f->seats > 0) {
        f->seats--;
        printf("Seat booked successfully!\n");
    } else {
        printf("No seats available!\n");
    }
}

void displayFlight(struct Flight f) {
    printf("Flight %d: %s to %s on %s - %d seats left\n",
           f.number, f.departure, f.destination, f.date, f.seats);
}

int main() {
    struct Flight f1 = {101, "New York", "London", "2024-01-15", 150};
    
    displayFlight(f1);
    bookSeat(&f1);
    displayFlight(f1);
    
    return 0;
}
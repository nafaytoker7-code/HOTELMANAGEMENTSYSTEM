#include <stdio.h>

#define MAX 50

struct User {
    char username[30];
    char password[30];
    char favColor[30]; 
    int role; 
    int active; 
};

struct Room {
    int roomNo;
    int hasAC; 
    int hasWindow; 
    int attachedBath; 
    int beds; 
    int price;
    int status; 
};

struct Booking {
    int id;
    char customerName[30];
    int roomNo;
    int persons;
    int days;
    int totalCost;
    int approved; 
    int paymentMethod; 
    int paid; 
    int checkinDate; 
    int checkoutDate;
    int active;
};

struct Service {
    char customerName[30];
    int roomNo;
    char type[30]; 
    int status; 
};

struct User users[MAX];
int userCount = 0;

struct Room rooms[MAX];
int roomCount = 0;

struct Booking bookings[MAX];
int bookingCount = 0;

struct Service requests[MAX];
int requestCount = 0;

int matchString(char str1[], char str2[]) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) {
            return 0;
        }
        i++;
    }
    if (str1[i] == '\0' && str2[i] == '\0') {
        return 1;
    }
    return 0;
}

void copyString(char dest[], char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void initSystem() {
    copyString(users[0].username, "admin");
    copyString(users[0].password, "admin");
    copyString(users[0].favColor, "blue");
    users[0].role = 1;
    users[0].active = 1;
    userCount++;

    rooms[0].roomNo = 101; rooms[0].hasAC = 1; rooms[0].hasWindow = 1; rooms[0].attachedBath = 1; rooms[0].beds = 2; rooms[0].price = 5000; rooms[0].status = 0;
    rooms[1].roomNo = 102; rooms[1].hasAC = 0; rooms[1].hasWindow = 0; rooms[1].attachedBath = 1; rooms[1].beds = 1; rooms[1].price = 2000; rooms[1].status = 0;
    rooms[2].roomNo = 103; rooms[2].hasAC = 1; rooms[2].hasWindow = 0; rooms[2].attachedBath = 1; rooms[2].beds = 1; rooms[2].price = 3500; rooms[2].status = 0;
    roomCount = 3;
}

void registerUser() {
    if (userCount >= MAX) {
        printf("System storage full! Cannot register more users.\n");
        return;
    }

    int roleChoice;
    printf("\n==== REGISTRATION ====\n");
    printf("1. Receptionist\n2. Staff\n3. Customer\nSelect Role: ");
    scanf("%d", &roleChoice);

    if (roleChoice < 1 || roleChoice > 3) {
        printf("Invalid choice.\n");
        return;
    }

    printf("Enter Username: ");
    scanf("%29s", users[userCount].username);
    printf("Enter Password: ");
    scanf("%29s", users[userCount].password);
    printf("Security Question: What is your favorite color? ");
    scanf("%29s", users[userCount].favColor);

    users[userCount].role = roleChoice + 1; 
    users[userCount].active = 1;
    userCount++;

    printf("Registration successful! You can now log in.\n");
}

void adminMenu() {
    int choice;
    char searchName[30];
    int i, found;

    do {
        printf("\n==== ADMIN MENU ====\n");
        printf("1. View Staff and Receptionists\n");
        printf("2. Delete Employee\n");
        printf("3. Search Employee\n");
        printf("4. Logout\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("\nEmployees:\n");
            found = 0;
            for (i = 0; i < userCount; i++) {
                if (users[i].active == 1 && (users[i].role == 2 || users[i].role == 3)) {
                    printf("Username: %s | Role: %d (%s)\n", users[i].username, users[i].role, (users[i].role == 2) ? "Receptionist" : "Staff");
                    found = 1;
                }
            }
            if (!found) printf("No employees found.\n");
        } else if (choice == 2) {
            printf("Enter username to delete: ");
            scanf("%29s", searchName);
            found = 0;
            for (i = 0; i < userCount; i++) {
                if (users[i].active == 1 && matchString(users[i].username, searchName)) {
                    if (users[i].role == 1) {
                        printf("Cannot delete Admin account!\n");
                    } else {
                        users[i].active = 0;
                        printf("Employee deleted.\n");
                    }
                    found = 1;
                    break;
                }
            }
            if (found == 0) printf("Employee not found.\n");
        } else if (choice == 3) {
            printf("Enter username to search: ");
            scanf("%29s", searchName);
            found = 0;
            for (i = 0; i < userCount; i++) {
                if (users[i].active == 1 && matchString(users[i].username, searchName)) {
                    printf("Found! Username: %s | Role: %d\n", users[i].username, users[i].role);
                    found = 1;
                    break;
                }
            }
            if (found == 0) printf("Employee not found.\n");
        }
    } while (choice != 4);
}

void receptionistMenu() {
    int choice;
    int i, j, id, found;

    do {
        printf("\n==== RECEPTIONIST MENU ====\n");
        printf("1. View Booking Requests & Approve\n");
        printf("2. Verify Payments & Generate Bill\n");
        printf("3. Check in Customer\n");
        printf("4. Check out Customer\n");
        printf("5. View Room Status\n");
        printf("6. Logout\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("\nPending Requests:\n");
            found = 0;
            for (i = 0; i < bookingCount; i++) {
                if (bookings[i].active == 1 && bookings[i].approved == 0) {
                    printf("ID: %d | Customer: %s | Room: %d | Days: %d\n", bookings[i].id, bookings[i].customerName, bookings[i].roomNo, bookings[i].days);
                    found = 1;
                }
            }
            if (!found) {
                printf("No pending requests.\n");
                continue;
            }
            printf("Enter ID to approve (0 to cancel): ");
            scanf("%d", &id);
            if (id != 0) {
                found = 0;
                for (i = 0; i < bookingCount; i++) {
                    if (bookings[i].id == id && bookings[i].active == 1 && bookings[i].approved == 0) {
                        bookings[i].approved = 1;
                        printf("Booking approved! Waiting for customer payment.\n");
                        found = 1;
                        break;
                    }
                }
                if (!found) printf("Invalid Booking ID.\n");
            }
        } else if (choice == 2) {
            printf("\nPayments to Verify (Front Desk):\n");
            found = 0;
            for (i = 0; i < bookingCount; i++) {
                if (bookings[i].active == 1 && bookings[i].approved == 1 && bookings[i].paid == 0 && bookings[i].paymentMethod == 2) {
                    printf("ID: %d | Customer: %s | Owe: %d\n", bookings[i].id, bookings[i].customerName, bookings[i].totalCost);
                    found = 1;
                }
            }
            if (!found) {
                printf("No payments pending verification.\n");
                continue;
            }
            printf("Enter ID to mark as paid and bill (0 to cancel): ");
            scanf("%d", &id);
            if (id != 0) {
                found = 0;
                for (i = 0; i < bookingCount; i++) {
                    if (bookings[i].id == id && bookings[i].active == 1 && bookings[i].paymentMethod == 2 && bookings[i].paid == 0) {
                        bookings[i].paid = 1;
                        for (j = 0; j < roomCount; j++) {
                            if (rooms[j].roomNo == bookings[i].roomNo) rooms[j].status = 2; // Booked
                        }
                        printf("Payment verified. Notification billed to customer.\n");
                        found = 1;
                        break;
                    }
                }
                if (!found) printf("Invalid Booking ID.\n");
            }
        } else if (choice == 3) {
            printf("Enter Booking ID to Check in: ");
            scanf("%d", &id);
            found = 0;
            for (i = 0; i < bookingCount; i++) {
                if (bookings[i].id == id && bookings[i].active == 1 && bookings[i].paid == 1) {
                    printf("Enter Check in Date (e.g., 15 for 15th): ");
                    scanf("%d", &bookings[i].checkinDate);
                    printf("Customer Checked in successfully.\n");
                    found = 1;
                    break;
                }
            }
            if (!found) printf("Booking ID not found or payment not clear.\n");
        } else if (choice == 4) {
            printf("Enter Booking ID to Check out: ");
            scanf("%d", &id);
            found = 0;
            for (i = 0; i < bookingCount; i++) {
                if (bookings[i].id == id && bookings[i].active == 1) {
                    printf("Enter Check out Date: ");
                    scanf("%d", &bookings[i].checkoutDate);
                    bookings[i].active = 0;
                    for (j = 0; j < roomCount; j++) {
                        if (rooms[j].roomNo == bookings[i].roomNo) rooms[j].status = 0; // Available again
                    }
                    printf("Customer Checked out. Room is now available.\n");
                    found = 1;
                    break;
                }
            }
            if (!found) printf("Active Booking ID not found.\n");
        } else if (choice == 5) {
            printf("\nRoom Status:\n");
            for (i = 0; i < roomCount; i++) {
                printf("Room %d | ", rooms[i].roomNo);
                if (rooms[i].status == 0) printf("Available\n");
                else if (rooms[i].status == 1) printf("Requested\n");
                else printf("Booked\n");
            }
        }
    } while (choice != 6);
}

void staffMenu() {
    int choice;
    int i, found;

    do {
        printf("\n==== STAFF MENU ====\n");
        printf("1. View Reserved Rooms (Maintenance)\n");
        printf("2. View Customer Service Requests\n");
        printf("3. Logout\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("\nReserved Rooms:\n");
            found = 0;
            for (i = 0; i < roomCount; i++) {
                if (rooms[i].status == 2) {
                    printf("Room %d needs active maintenance/service.\n", rooms[i].roomNo);
                    found = 1;
                }
            }
            if (!found) printf("No rooms currently occupied/reserved.\n");
        } else if (choice == 2) {
            printf("\nCustomer Requests:\n");
            found = 0;
            for (i = 0; i < requestCount; i++) {
                if (requests[i].status == 0) {
                    printf("Room %d | Customer: %s | Request: %s\n", requests[i].roomNo, requests[i].customerName, requests[i].type);
                    requests[i].status = 1; 
                    found = 1;
                }
            }
            if (found) {
                printf("All pending requests marked as seen and handled.\n");
            } else {
                printf("No pending service requests.\n");
            }
        }
    } while (choice != 3);
}

void customerMenu(char currentUser[]) {
    int choice;
    int i, roomSelect;

    do {
        printf("\n==== CUSTOMER MENU ====\n");
        printf("1. View Available Rooms\n");
        printf("2. Book Reservation\n");
        printf("3. Check Notifications & Pay\n");
        printf("4. Request Service from Staff\n");
        printf("5. Logout\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("\nAvailable Rooms:\n");
            int found = 0;
            for (i = 0; i < roomCount; i++) {
                if (rooms[i].status == 0) {
                    printf("Room %d | Price: %d | ", rooms[i].roomNo, rooms[i].price);
                    if (rooms[i].hasAC == 1) printf("AC | "); else printf("No AC | ");
                    if (rooms[i].hasWindow == 1) printf("Window | "); else printf("No Window | ");
                    if (rooms[i].attachedBath == 1) printf("Attached Bath | "); else printf("Common Bath | ");
                    printf("%d Bed(s)\n", rooms[i].beds);
                    found = 1;
                }
            }
            if (!found) printf("Sorry, no rooms available at the moment.\n");
        } else if (choice == 2) {
            if (bookingCount >= MAX) {
                printf("Booking limit reached. Cannot accept requests.\n");
                continue;
            }
            printf("Enter Room Number to book: ");
            scanf("%d", &roomSelect);
            int found = 0;
            for (i = 0; i < roomCount; i++) {
                if (rooms[i].roomNo == roomSelect && rooms[i].status == 0) {
                    bookings[bookingCount].id = bookingCount + 100;
                    copyString(bookings[bookingCount].customerName, currentUser);
                    bookings[bookingCount].roomNo = roomSelect;
                    printf("How many persons? ");
                    scanf("%d", &bookings[bookingCount].persons);
                    printf("How many days? ");
                    scanf("%d", &bookings[bookingCount].days);
                    
                    bookings[bookingCount].totalCost = bookings[bookingCount].days * rooms[i].price;
                    bookings[bookingCount].approved = 0;
                    bookings[bookingCount].paid = 0;
                    bookings[bookingCount].paymentMethod = 0; // Not chosen yet
                    bookings[bookingCount].active = 1;
                    
                    rooms[i].status = 1; // Requested
                    bookingCount++;
                    printf("Reservation requested! Total cost will be: %d. Wait for receptionist approval.\n", bookings[bookingCount-1].totalCost);
                    found = 1;
                    break;
                }
            }
            if (!found) printf("Room is either invalid or already occupied.\n");
        } else if (choice == 3) {
            printf("\nYour Notifications:\n");
            int found = 0;
            for (i = 0; i < bookingCount; i++) {
                if (matchString(bookings[i].customerName, currentUser) && bookings[i].active == 1) {
                    found = 1;
                    if (bookings[i].approved == 1 && bookings[i].paid == 0) {
                        if (bookings[i].paymentMethod == 2) {
                            printf("Booking %d is APPROVED! Total Cost: %d\n", bookings[i].id, bookings[i].totalCost);
                            printf("Status: Please pay at the front desk. Receptionist verification pending.\n");
                        } else {
                            printf("Booking %d is APPROVED! Total Cost: %d\n", bookings[i].id, bookings[i].totalCost);
                            printf("Select Payment Method (1 for Online, 2 for Front Desk): ");
                            scanf("%d", &bookings[i].paymentMethod);
                            if (bookings[i].paymentMethod == 1) {
                                printf("Processing online payment... Paid successfully!\n");
                                bookings[i].paid = 1;
                                int j;
                                for (j = 0; j < roomCount; j++) {
                                    if (rooms[j].roomNo == bookings[i].roomNo) rooms[j].status = 2; // Booked
                                }
                            } else if (bookings[i].paymentMethod == 2) {
                                printf("Please pay at the front desk. Receptionist will verify.\n");
                            } else {
                                printf("Invalid Choice.\n");
                                bookings[i].paymentMethod = 0;
                            }
                        }
                    } else if (bookings[i].approved == 1 && bookings[i].paid == 1) {
                        printf("Booking %d is PAID and CONFIRMED.\n", bookings[i].id);
                    } else {
                        printf("Booking %d is still pending approval.\n", bookings[i].id);
                    }
                }
            }
            if (!found) printf("No active bookings found for your account.\n");
        } else if (choice == 4) {
            if (requestCount >= MAX) {
                printf("Service system busy. Try again later.\n");
                continue;
            }
            printf("Enter your room number: ");
            scanf("%d", &requests[requestCount].roomNo);
            copyString(requests[requestCount].customerName, currentUser);
            printf("What do you need? (food/cleaning/snacks): ");
            scanf("%29s", requests[requestCount].type);
            requests[requestCount].status = 0;
            requestCount++;
            printf("Request sent to staff.\n");
        }
    } while (choice != 5);
}

void login() {
    char inputUser[30];
    char inputPass[30];
    int i, found = 0;

    printf("\n==== LOGIN ====\n");
    printf("Username: ");
    scanf("%29s", inputUser);
    printf("Password: ");
    scanf("%29s", inputPass);

    for (i = 0; i < userCount; i++) {
        if (users[i].active == 1 && matchString(users[i].username, inputUser) && matchString(users[i].password, inputPass)) {
            found = 1;
            printf("Login successful! Welcome %s.\n", users[i].username);
            
            if (users[i].role == 1) adminMenu();
            else if (users[i].role == 2) receptionistMenu();
            else if (users[i].role == 3) staffMenu();
            else if (users[i].role == 4) customerMenu(users[i].username);
            
            break;
        }
    }

    if (found == 0) {
        printf("Wrong Username or Password.\n");
    }
}

int main() {
    int choice;
    initSystem();

    do {
        printf("\n WELCOME TO THE HOTEL \n");
        printf("1. Login\n");
        printf("2. Register\n");
        printf("3. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            login();
        } else if (choice == 2) {
            registerUser();
        } else if (choice == 3) {
            printf("Goodbye!\n");
        } else {
            printf("Invalid Choice!\n");
        }
    } while (choice != 3);

    return 0;
}

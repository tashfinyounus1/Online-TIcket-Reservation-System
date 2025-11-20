#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#ifdef _WIN32
#include <windows.h>
#define CLEAR "cls"
#else
#include <unistd.h>
#define CLEAR "clear"
#endif

#define MAX_BUSES 50
#define MAX_TRAINS 50
#define MAX_FLIGHTS 50
#define MAX_BOOKINGS 500
#define MAX_USERS 100
#define SEATS_PER_VEHICLE 40
#define SEATS_PER_ROW 4

typedef struct {
    int id;
    char route[100];
    char from[50];
    char to[50];
    char departure[20];
    char arrival[20];
    int availableSeats;
    float price;
    int seats[SEATS_PER_VEHICLE];
} Vehicle;

typedef struct {
    int bookingId;
    int userId;
    int vehicleId;
    char vehicleType[20];
    char passengerName[100];
    char passengerPhone[20];
    char seatNumber[5]; 
    float amount;
    char bookingDate[30];
    int isActive;
} Booking;

typedef struct {
    int id;
    char username[50];
    char password[50];
    char name[100];
    char phone[20];
    char email[100];
} User;

Vehicle buses[MAX_BUSES];
Vehicle trains[MAX_TRAINS];
Vehicle flights[MAX_FLIGHTS];
Booking bookings[MAX_BOOKINGS];
User users[MAX_USERS];

int busCount = 0;
int trainCount = 0;
int flightCount = 0;
int bookingCount = 0;
int userCount = 0;
int currentUserId = -1;

void setColor(int color) {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
#else
    printf("\033[1;%dm", 30 + color);
#endif
}

void resetColor() {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 7);
#else
    printf("\033[0m");
#endif
}

void delay(int milliseconds) {
#ifdef _WIN32
    Sleep(milliseconds);
#else
    struct timespec ts;
    ts.tv_sec = milliseconds / 1000;
    ts.tv_nsec = (milliseconds % 1000) * 1000000L;
    nanosleep(&ts, NULL);
#endif
}

void printWithDelay(const char* text, int delayMs) {
    for (int i = 0; text[i] != '\0'; i++) {
        printf("%c", text[i]);
        fflush(stdout);
        delay(delayMs);
    }
}

void printHeader() {
    system(CLEAR);
    setColor(3);
    printf("\n");
    printf("  ╔══════════════════════════════════════════════════════════════╗\n");
    printf("  ║                                                              ║\n");
    printf("  ║        ONLINE TICKET RESERVATION SYSTEM - BANGLADESH         ║\n");
    printf("  ║                                                              ║\n");
    printf("  ╚══════════════════════════════════════════════════════════════╝\n");
    resetColor();
    printf("\n");
}

void animatedWelcome() {
    system(CLEAR);
    printf("\n\n\n\n");

    setColor(6);
    printWithDelay("                    W E L C O M E   T O\n\n", 50);
    delay(300);

    setColor(2);
    printWithDelay("        ╔═══════════════════════════════════════════╗\n", 20);
    printWithDelay("        ║  BANGLADESH TICKET RESERVATION SYSTEM     ║\n", 20);
    printWithDelay("        ╚═══════════════════════════════════════════╝\n", 20);

    delay(500);
    setColor(5);
    printWithDelay("\n              Bus | Train | Flight Booking\n", 40);

    resetColor();
    delay(1000);
}

void loadingAnimation(const char* message) {
    printf("\n  %s", message);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            printf(".");
            fflush(stdout);
            delay(200);
        }
        printf("\b\b\b\b\b     \b\b\b\b\b");
        fflush(stdout);
    }
    printf("\n");
}

int isValidPhone(const char* phone) {
    if (strlen(phone) != 11) return 0;
    for (int i = 0; phone[i] != '\0'; i++) {
        if (!isdigit(phone[i])) return 0;
    }
    if (strncmp(phone, "013", 3) == 0 || strncmp(phone, "014", 3) == 0 ||
        strncmp(phone, "015", 3) == 0 || strncmp(phone, "016", 3) == 0 ||
        strncmp(phone, "017", 3) == 0 || strncmp(phone, "018", 3) == 0 ||
        strncmp(phone, "019", 3) == 0) {
        return 1;
    }
    return 0;
}

int isValidPassword(const char* password) {
    int hasUpper = 0;
    int hasDigit = 0;
    int hasSymbol = 0;

    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) hasUpper = 1;
        else if (isdigit(password[i])) hasDigit = 1;
        else if (!isalnum(password[i])) hasSymbol = 1;
    }
    return hasUpper && hasDigit && hasSymbol;
}

int isValidName(const char* name) {
    if (name == NULL || name[0] == '\0') return 0;
    for (int i = 0; name[i] != '\0'; i++) {
        if (!isalpha(name[i]) && !isspace(name[i]) && name[i] != '.') return 0;
    }
    return 1;
}

int isValidEmail(const char* email) {
    for (int i = 0; email[i] != '\0'; i++) {
        if (isupper(email[i])) return 0; 
    }
    
    char *at = strchr(email, '@');
    if (at == NULL || at == email || *(at + 1) == '\0') return 0;

    char *dot = strchr(at, '.');
    if (dot == NULL || dot == at + 1 || *(dot + 1) == '\0') return 0;

    return 1;
}

int isValidUsername(const char* username) {
    if (username == NULL || username[0] == '\0') return 0;
    for (int i = 0; username[i] != '\0'; i++) {
        if (isspace(username[i])) return 0;
    }
    return 1;
}

int seatToIndex(const char* seatNumber) {
    if (strlen(seatNumber) < 2 || strlen(seatNumber) > 3) return -1;

    char rowChar = toupper(seatNumber[0]);
    int colNum = atoi(&seatNumber[1]);

    if (rowChar < 'A' || rowChar > 'A' + (SEATS_PER_VEHICLE / SEATS_PER_ROW) - 1) return -1;
    if (colNum < 1 || colNum > SEATS_PER_ROW) return -1;

    int rowIndex = rowChar - 'A';
    int colIndex = colNum - 1;

    return (rowIndex * SEATS_PER_ROW) + colIndex;
}

void saveVehicleData(const char* filename, Vehicle vehicles[], int count) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) return;

    fwrite(&count, sizeof(int), 1, fp);

    fwrite(vehicles, sizeof(Vehicle), count, fp);

    fclose(fp);
}

int loadVehicleData(const char* filename, Vehicle vehicles[], int max_count) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) return 0;

    int count = 0;
    if (fread(&count, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    if (count > max_count) count = max_count;

    fread(vehicles, sizeof(Vehicle), count, fp);

    fclose(fp);
    return count;
}

void loadBookingData() {
    FILE *fp = fopen("bookings.dat", "rb");
    if (fp == NULL) {
        bookingCount = 0;
        return;
    }

    if (fread(&bookingCount, sizeof(int), 1, fp) != 1) {
        bookingCount = 0;
        fclose(fp);
        return;
    }

    if (bookingCount > MAX_BOOKINGS) bookingCount = MAX_BOOKINGS;
    fread(bookings, sizeof(Booking), bookingCount, fp);

    fclose(fp);
}

void saveBookingData() {
    FILE *fp = fopen("bookings.dat", "wb");
    if (fp == NULL) return;

    fwrite(&bookingCount, sizeof(int), 1, fp);
    fwrite(bookings, sizeof(Booking), bookingCount, fp);

    fclose(fp);
}

void saveData() {
    saveVehicleData("buses.dat", buses, busCount);
    saveVehicleData("trains.dat", trains, trainCount);
    saveVehicleData("flights.dat", flights, flightCount);
    saveBookingData();

    FILE *fp = fopen("users.dat", "wb");
    if (fp == NULL) return;

    fwrite(&userCount, sizeof(int), 1, fp);
    fwrite(users, sizeof(User), userCount, fp);

    fclose(fp);
}

void loadData() {
    FILE *fp = fopen("users.dat", "rb");
    if (fp != NULL) {
        if (fread(&userCount, sizeof(int), 1, fp) == 1) {
            if (userCount > MAX_USERS) userCount = MAX_USERS;
            fread(users, sizeof(User), userCount, fp);
        } else {
            userCount = 0;
        }
        fclose(fp);
    } else {
        userCount = 0;
    }

    busCount = loadVehicleData("buses.dat", buses, MAX_BUSES);
    trainCount = loadVehicleData("trains.dat", trains, MAX_TRAINS);
    flightCount = loadVehicleData("flights.dat", flights, MAX_FLIGHTS);

    loadBookingData();
}

void initializeData() {
    if (busCount == 0 && trainCount == 0 && flightCount == 0) {
        
        strcpy(buses[0].route, "Dhaka - Chittagong Express");
        strcpy(buses[0].from, "Dhaka");
        strcpy(buses[0].to, "Chittagong");
        strcpy(buses[0].departure, "08:00 AM");
        strcpy(buses[0].arrival, "02:00 PM");
        buses[0].id = 1001;
        buses[0].availableSeats = SEATS_PER_VEHICLE;
        buses[0].price = 650.0;
        
        busCount = 1;
        
        strcpy(trains[0].route, "Suborno Express");
        strcpy(trains[0].from, "Dhaka");
        strcpy(trains[0].to, "Chittagong");
        trains[0].id = 2001;
        trains[0].availableSeats = SEATS_PER_VEHICLE;
        trains[0].price = 550.0;
        trainCount = 1;

        strcpy(flights[0].route, "Biman Bangladesh - BG101");
        strcpy(flights[0].from, "Dhaka");
        strcpy(flights[0].to, "Chittagong");
        flights[0].id = 3001;
        flights[0].availableSeats = SEATS_PER_VEHICLE;
        flights[0].price = 4500.0;
        flightCount = 1;
        
        saveData();
    }
}


void displayVehicles(Vehicle vehicles[], int count, const char* type) {
    printHeader();
    setColor(6);
    printf("  ═══════════════════════════════════════════════════════════════\n");
    printf("                    AVAILABLE %sS\n", type);
    printf("  ═══════════════════════════════════════════════════════════════\n\n");
    resetColor();

    if (count == 0) {
        setColor(4);
        printf("  No %ss available at the moment.\n", type);
        resetColor();
        return;
    }

    for (int i = 0; i < count; i++) {
        setColor(2);
        printf("  [%d] ", i + 1);
        resetColor();
        printf("%s\n", vehicles[i].route);

        printf("      ID: %d | From: ", vehicles[i].id);
        setColor(3);
        printf("%s", vehicles[i].from);
        resetColor();
        printf(" → To: ");
        setColor(3);
        printf("%s\n", vehicles[i].to);
        resetColor();

        printf("      Departure: %s | Arrival: %s\n",
               vehicles[i].departure, vehicles[i].arrival);

        printf("      Available Seats: ");
        if (vehicles[i].availableSeats > 10) {
            setColor(2);
        } else if (vehicles[i].availableSeats > 5) {
            setColor(6);
        } else {
            setColor(4);
        }
        printf("%d", vehicles[i].availableSeats);
        resetColor();

        printf(" | Price: ");
        setColor(5);
        printf("%.2f BDT\n", vehicles[i].price);
        resetColor();
        printf("\n");
    }
}

void displaySeatLayout(Vehicle* vehicle) {
    printf("\n  Seat Layout (");
    setColor(2);
    printf("O");
    resetColor();
    printf(" = Available, ");
    setColor(4);
    printf("X");
    resetColor();
    printf(" = Booked)\n\n");

    printf("         FRONT\n");
    printf("     ═════════════\n");

    int rows = SEATS_PER_VEHICLE / SEATS_PER_ROW;

    for (int i = 0; i < rows; i++) {
        printf("     ");
        for (int j = 0; j < SEATS_PER_ROW; j++) {
            int index = (i * SEATS_PER_ROW) + j;
            char rowChar = 'A' + i;
            char seatLabel[5];
            sprintf(seatLabel, "%c%d", rowChar, j + 1);

            printf("[");
            if (vehicle->seats[index] == 0) {
                setColor(2);
                printf("%s O", seatLabel);
            } else {
                setColor(4);
                printf("%s X", seatLabel);
            }
            resetColor();
            printf("]");

            if ((j + 1) % 2 == 0 && j != SEATS_PER_ROW - 1) {
                printf("  "); 
            }
        }
        printf("\n");
    }

    printf("     ═════════════\n");
    printf("         BACK\n\n");
}

int bookSeat(Vehicle* vehicle, const char* seatNumber) {
    int seatIndex = seatToIndex(seatNumber);

    if (seatIndex == -1) {
        return 0;
    }

    if (vehicle->seats[seatIndex] == 1) {
        return 0;
    }

    vehicle->seats[seatIndex] = 1;
    vehicle->availableSeats--;
    return 1;
}


void registerUser() {
    printHeader();
    setColor(6);
    printf("  ═══════════════════════════════════════════════════════════════\n");
    printf("                    USER REGISTRATION\n");
    printf("  ═══════════════════════════════════════════════════════════════\n\n");
    resetColor();
    printf("  Enter 0 to go back to Main Menu.\n\n");

    if (userCount >= MAX_USERS) {
        setColor(4);
        printf("  User limit reached. Cannot register new users.\n");
        resetColor();
        return;
    }

    User newUser;
    newUser.id = userCount + 1;
    char inputBuffer[100];

    getchar(); 

    while (1) {
        printf("  Enter Username (no spaces): ");
        if (fgets(inputBuffer, sizeof(inputBuffer), stdin) == NULL) continue;
        
        inputBuffer[strcspn(inputBuffer, "\n")] = 0; 

        if (strcmp(inputBuffer, "0") == 0) return;

        if (!isValidUsername(inputBuffer)) { 
            setColor(4);
            printf("\n  Invalid Username! Username cannot contain spaces.\n");
            resetColor();
            continue;
        }

        int usernameExists = 0;
        for (int i = 0; i < userCount; i++) {
            if (strcmp(users[i].username, inputBuffer) == 0) {
                usernameExists = 1;
                break;
            }
        }

        if (usernameExists) {
            setColor(4);
            printf("\n  Username already exists! Please try a different one.\n");
            resetColor();
        } else {
            strcpy(newUser.username, inputBuffer);
            break;
        }
    }
    
    while (1) {
        printf("  Enter Password (e.g., P@ss123 - needs uppercase, digit, symbol): ");
        scanf("%s", newUser.password);
        if (strcmp(newUser.password, "0") == 0) return;

        if (isValidPassword(newUser.password)) {
            char confirmPassword[50];
            printf("  Confirm Password: ");
            scanf("%s", confirmPassword);

            if (strcmp(newUser.password, confirmPassword) == 0) {
                break;
            } else {
                setColor(4);
                printf("\n  Passwords do not match! Please try again.\n");
                resetColor();
            }

        } else {
            setColor(4);
            printf("\n  Invalid Password! Criteria:\n");
            printf("  - Must contain at least one **uppercase letter** (A-Z).\n");
            printf("  - Must contain at least one **digit** (0-9).\n");
            printf("  - Must contain at least one **symbol** (e.g., @, #, $).\n");
            resetColor();
        }
    }

    while (1) {
        printf("  Enter Full Name: ");
        getchar(); 
        fgets(newUser.name, sizeof(newUser.name), stdin);
        newUser.name[strcspn(newUser.name, "\n")] = 0;

        if (strcmp(newUser.name, "0") == 0) return;

        if (isValidName(newUser.name)) {
            break;
        } else {
            setColor(4);
            printf("\n  Invalid Name! Name must contain **alphabets, spaces, and dot (.) only**.\n");
            resetColor();
        }
    }

    while (1) {
        printf("  Enter Phone Number (11 digits, starts with 013/014/015/etc.): ");
        scanf("%s", newUser.phone);
        if (strcmp(newUser.phone, "0") == 0) return;

        if (isValidPhone(newUser.phone)) {
            break;
        } else {
            setColor(4);
            printf("\n  Invalid Phone Number! Criteria:\n");
            printf("  - Must be **11 digits** long.\n");
            printf("  - Must contain **numbers only**.\n");
            printf("  - Must start with **013, 014, 015, 016, 017, 018, or 019**.\n");
            resetColor();
        }
    }

    while (1) {
        printf("  Enter Email (e.g., user@domain.com, NO uppercase letters): ");
        scanf("%s", newUser.email);
        if (strcmp(newUser.email, "0") == 0) return;

        if (isValidEmail(newUser.email)) {
            break;
        } else {
            setColor(4);
            printf("\n  Invalid Email! Please enter a valid email (e.g., user@example.com) and ensure it has **NO uppercase letters**.\n");
            resetColor();
        }
    }

    users[userCount] = newUser;
    userCount++;

    loadingAnimation("  Registering user");
    saveData(); 

    setColor(2);
    printf("\n  ✓ Registration successful!\n");
    printf("  Your User ID is: %d\n", newUser.id);
    resetColor();
}

int loginUser() {
    printHeader();
    setColor(6);
    printf("  ═══════════════════════════════════════════════════════════════\n");
    printf("                        USER LOGIN\n");
    printf("  ═══════════════════════════════════════════════════════════════\n\n");
    resetColor();
    printf("  Enter 0 in any field to go back to Main Menu.\n\n");

    char username[50];
    char password[50];

    printf("  Enter Username: ");
    scanf("%s", username);
    if (strcmp(username, "0") == 0) return 0;

    printf("  Enter Password: ");
    scanf("%s", password);
    if (strcmp(password, "0") == 0) return 0;

    loadingAnimation("  Verifying credentials");

    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {
            currentUserId = users[i].id;
            setColor(2);
            printf("\n  ✓ Login successful! Welcome, %s\n", users[i].name);
            resetColor();
            delay(1500);
            return 1;
        }
    }

    setColor(4);
    printf("\n  ✗ Invalid username or password!\n");
    resetColor();
    delay(1500);
    return 0;
}

void bookTicket(Vehicle vehicles[], int count, const char* vehicleType) {
    printHeader();

    if (currentUserId == -1) {
        setColor(4);
        printf("  Please login first to book tickets!\n");
        resetColor();
        return;
    }

    displayVehicles(vehicles, count, vehicleType);

    printf("\n  Enter %s number (1-%d) or 0 to go back: ", vehicleType, count);
    int choice;
    scanf("%d", &choice);

    if (choice == 0) {
        return;
    }

    if (choice < 1 || choice > count) {
        setColor(4);
        printf("\n  Invalid selection!\n");
        resetColor();
        return;
    }

    Vehicle* selectedVehicle = &vehicles[choice - 1];

    if (selectedVehicle->availableSeats == 0) {
        setColor(4);
        printf("\n  Sorry, no seats available!\n");
        resetColor();
        return;
    }

    displaySeatLayout(selectedVehicle);
    
    char seatNumberStr[5];
    int seatIndex;

    while(1) {
        printf("  Select seat number (e.g., A1, J4) or 0 to go back: ");
        scanf("%s", seatNumberStr);

        if (strcmp(seatNumberStr, "0") == 0) return;

        seatIndex = seatToIndex(seatNumberStr);

        if (seatIndex == -1) {
            setColor(4);
            printf("\n  Invalid seat format or number. Enter a valid seat (e.g., A1 to J4).\n");
            resetColor();
        } else if (bookSeat(selectedVehicle, seatNumberStr)) {
            break; 
        } else {
            setColor(4);
            printf("\n  Seat %s is already booked or invalid!\n", seatNumberStr);
            resetColor();
        }
    }


    Booking newBooking;
    newBooking.bookingId = bookingCount + 1;
    newBooking.userId = currentUserId;
    newBooking.vehicleId = selectedVehicle->id;
    strcpy(newBooking.vehicleType, vehicleType);
    strcpy(newBooking.seatNumber, seatNumberStr); 
    newBooking.amount = selectedVehicle->price;
    newBooking.isActive = 1;
    char phoneBuffer[20];

    printf("\n  Enter Passenger Name: ");
    getchar();
    fgets(newBooking.passengerName, sizeof(newBooking.passengerName), stdin);
    newBooking.passengerName[strcspn(newBooking.passengerName, "\n")] = 0;

    while (1) {
        printf("  Enter Phone Number (11 digits, starts with 013/014/015/etc.): ");
        scanf("%s", phoneBuffer);
        
        if (isValidPhone(phoneBuffer)) {
            strcpy(newBooking.passengerPhone, phoneBuffer);
            break;
        } else {
            setColor(4);
            printf("\n  Invalid Phone Number! Criteria:\n");
            printf("  - Must be **11 digits** long.\n");
            printf("  - Must contain **numbers only**.\n");
            printf("  - Must start with **013, 014, 015, 016, 017, 018, or 019**.\n");
            resetColor();
        }
    }

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(newBooking.bookingDate, "%02d-%02d-%d %02d:%02d:%02d",
            tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900,
            tm.tm_hour, tm.tm_min, tm.tm_sec);

    bookings[bookingCount] = newBooking;
    bookingCount++;

    loadingAnimation("  Processing booking");
    saveData(); 

    printHeader();
    setColor(2);
    printf("  ╔══════════════════════════════════════════════════════════════╗\n");
    printf("  ║                   BOOKING CONFIRMED!                         ║\n");
    printf("  ╚══════════════════════════════════════════════════════════════╝\n\n");
    resetColor();

    printf("  Booking ID: ");
    setColor(6);
    printf("%d\n", newBooking.bookingId);
    resetColor();

    printf("  Passenger: %s\n", newBooking.passengerName);
    printf("  Phone: %s\n", newBooking.passengerPhone);
    printf("  %s: %s\n", vehicleType, selectedVehicle->route);
    printf("  From: %s → To: %s\n", selectedVehicle->from, selectedVehicle->to);
    printf("  Departure: %s | Arrival: %s\n",
           selectedVehicle->departure, selectedVehicle->arrival);
    printf("  Seat Number: ");
    setColor(5);
    printf("%s\n", newBooking.seatNumber); 
    resetColor();

    printf("  Amount: ");
    setColor(2);
    printf("%.2f BDT\n", newBooking.amount);
    resetColor();

    printf("  Booking Date: %s\n", newBooking.bookingDate);

    printf("\n");
    setColor(3);
    printf("  Please save your Booking ID for future reference.\n");
    resetColor();
}

void viewMyBookings() {
    printHeader();

    if (currentUserId == -1) {
        setColor(4);
        printf("  Please login first!\n");
        resetColor();
        return;
    }

    setColor(6);
    printf("  ═══════════════════════════════════════════════════════════════\n");
    printf("                      MY BOOKINGS\n");
    printf("  ═══════════════════════════════════════════════════════════════\n\n");
    resetColor();

    int found = 0;
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].userId == currentUserId && bookings[i].isActive) {
            found = 1;

            setColor(2);
            printf("  Booking ID: %d\n", bookings[i].bookingId);
            resetColor();

            printf("  Passenger: %s\n", bookings[i].passengerName);
            printf("  Phone: %s\n", bookings[i].passengerPhone);
            printf("  Type: %s | Vehicle ID: %d\n",
                   bookings[i].vehicleType, bookings[i].vehicleId);
            printf("  Seat: %s | Amount: %.2f BDT\n", 
                   bookings[i].seatNumber, bookings[i].amount);
            printf("  Booking Date: %s\n", bookings[i].bookingDate);

            setColor(6);
            printf("  ───────────────────────────────────────────────────────────\n");
            resetColor();
        }
    }

    if (!found) {
        setColor(4);
        printf("  No active bookings found.\n");
        resetColor();
    }
}

void cancelBooking() {
    printHeader();

    if (currentUserId == -1) {
        setColor(4);
        printf("  Please login first!\n");
        resetColor();
        return;
    }

    setColor(6);
    printf("  ═══════════════════════════════════════════════════════════════\n");
    printf("                    CANCEL BOOKING\n");
    printf("  ═══════════════════════════════════════════════════════════════\n\n");
    resetColor();
    printf("  Enter 0 to go back to Main Menu.\n\n");

    int userHasBookings = 0;
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].userId == currentUserId && bookings[i].isActive) {
            userHasBookings = 1;
            break;
        }
    }
    
    if (!userHasBookings) {
        setColor(4);
        printf("  No bookings found. Please book first!\n");
        resetColor();
        return;
    }

    int bookingId;
    printf("  Enter Booking ID to cancel: ");
    scanf("%d", &bookingId);

    if (bookingId == 0) return;

    int found = 0;
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].bookingId == bookingId &&
            bookings[i].userId == currentUserId &&
            bookings[i].isActive) {
            found = 1;
            
            int seatIndex = seatToIndex(bookings[i].seatNumber); 

            Vehicle* vehicle = NULL;
            if (strcmp(bookings[i].vehicleType, "BUS") == 0) {
                for (int j = 0; j < busCount; j++) {
                    if (buses[j].id == bookings[i].vehicleId) {
                        vehicle = &buses[j];
                        break;
                    }
                }
            } else if (strcmp(bookings[i].vehicleType, "TRAIN") == 0) {
                for (int j = 0; j < trainCount; j++) {
                    if (trains[j].id == bookings[i].vehicleId) {
                        vehicle = &trains[j];
                        break;
                    }
                }
            } else if (strcmp(bookings[i].vehicleType, "FLIGHT") == 0) {
                for (int j = 0; j < flightCount; j++) {
                    if (flights[j].id == bookings[i].vehicleId) {
                        vehicle = &flights[j];
                        break;
                    }
                }
            }

            if (vehicle != NULL && seatIndex != -1) {
                vehicle->seats[seatIndex] = 0; 
                vehicle->availableSeats++;
            }

            bookings[i].isActive = 0;

            loadingAnimation("  Cancelling booking");
            saveData(); 

            setColor(2);
            printf("\n  ✓ Booking cancelled successfully!\n");
            printf("  Refund amount: %.2f BDT will be processed.\n",
                   bookings[i].amount);
            resetColor();
            break;
        }
    }

    if (!found) {
        setColor(4);
        printf("\n  Booking not found or already cancelled!\n");
        resetColor();
    }
}

void searchVehicles() {
    printHeader();
    setColor(6);
    printf("  ═══════════════════════════════════════════════════════════════\n");
    printf("                    SEARCH VEHICLES\n");
    printf("  ═══════════════════════════════════════════════════════════════\n\n");
    resetColor();
    printf("  Enter 0 in any field to go back to Main Menu.\n\n");

    char from[50], to[50];

    printf("  Enter From Location: ");
    scanf("%s", from);
    if (strcmp(from, "0") == 0) return;

    printf("  Enter To Location: ");
    scanf("%s", to);
    if (strcmp(to, "0") == 0) return;


    loadingAnimation("  Searching available routes");

    printf("\n");
    setColor(3);
    printf("  Search Results for: %s → %s\n\n", from, to);
    resetColor();

    int found = 0;

    setColor(5);
    printf("  BUSES:\n");
    resetColor();
    for (int i = 0; i < busCount; i++) {
        if (strcasecmp(buses[i].from, from) == 0 &&
            strcasecmp(buses[i].to, to) == 0) {
            found = 1;
                        printf("    • %s | ID: %d | %.2f BDT | Seats: %d\n",
                   buses[i].route, buses[i].id, buses[i].price,
                   buses[i].availableSeats);
        }
    }

    printf("\n");
    setColor(5);
    printf("  TRAINS:\n");
    resetColor();
    for (int i = 0; i < trainCount; i++) {
        if (strcasecmp(trains[i].from, from) == 0 &&
            strcasecmp(trains[i].to, to) == 0) {
            found = 1;
                        printf("    • %s | ID: %d | %.2f BDT | Seats: %d\n",
                   trains[i].route, trains[i].id, trains[i].price,
                   trains[i].availableSeats);
        }
    }

    printf("\n");
    setColor(5);
    printf("  FLIGHTS:\n");
    resetColor();
    for (int i = 0; i < flightCount; i++) {
        if (strcasecmp(flights[i].from, from) == 0 &&
            strcasecmp(flights[i].to, to) == 0) {
            found = 1;
            printf("    • %s | ID: %d | %.2f BDT | Seats: %d\n",
                   flights[i].route, flights[i].id, flights[i].price,
                   flights[i].availableSeats);
        }
    }

    if (!found) {
        setColor(4);
        printf("\n  No routes found matching your search.\n");
        resetColor();
    }
}

void mainMenu() {
    int choice;

    while (1) {
        printHeader();
        setColor(6);
        printf("  ═══════════════════════════════════════════════════════════════\n");
        printf("                        MAIN MENU\n");
        printf("  ═══════════════════════════════════════════════════════════════\n\n");
        resetColor();

        if (currentUserId != -1) {
            setColor(2);
            printf("  Logged in as: %s\n\n", users[currentUserId - 1].username);
            resetColor();
        } else {
            setColor(4);
            printf("  STATUS: Not Logged In\n\n");
            resetColor();
        }

        printf("  [1] Register\n");
        printf("  [2] Login\n");
        printf("  [3] Book Bus Ticket\n");
        printf("  [4] Book Train Ticket\n");
        printf("  [5] Book Flight Ticket\n");
        printf("  [6] View My Bookings\n");
        printf("  [7] Cancel Booking\n");
        printf("  [8] Search Vehicles\n");
        if (currentUserId != -1) {
            printf("  [9] Logout\n");
        }
        printf("  [0] Exit (Data is automatically saved)\n");

        printf("\n  Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n');
            choice = -1;
        }

        if (choice == 9 && currentUserId != -1) {
            currentUserId = -1;
            setColor(2);
            printf("\n  ✓ Successfully logged out.\n");
            resetColor();
            delay(1500);
            continue;
        }

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                bookTicket(buses, busCount, "BUS");
                break;
            case 4:
                bookTicket(trains, trainCount, "TRAIN");
                break;
            case 5:
                bookTicket(flights, flightCount, "FLIGHT");
                break;
            case 6:
                viewMyBookings();
                break;
            case 7:
                cancelBooking();
                break;
            case 8:
                searchVehicles();
                break;
            case 0:
                printHeader();
                setColor(2);
                printf("  Thank you for using the Online Ticket System!\n");
                resetColor();
                exit(0);
            default:
                if (choice != 9) {
                    setColor(4);
                    printf("  Invalid choice! Try again.\n");
                    resetColor();
                    delay(1500);
                }
        }

        printf("\nPress Enter to continue...");
        getchar();
        getchar();
    }
}
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    system("chcp 65001 >nul");
#endif

    setbuf(stdout, NULL);
    
    loadData(); 
    initializeData(); 
    
    animatedWelcome();
    mainMenu();
    return 0;
}
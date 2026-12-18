#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>

using namespace std;

const int MAX_VEHICLES = 5;
const int MAX_TRANSACTIONS = 100;

struct Transaction {
    string customerName;
    string customerPhone;
    int rentedDays;
    double totalFee;
    bool isActive;
};

struct Vehicle {
    int id;
    string model;
    string category;
    double dailyRate;
    bool isAvailable;
    Transaction currentRecord;
};

// Separate transaction history array
struct HistoryRecord {
    int vehicleId;
    string vehicleModel;
    Transaction record;
};

HistoryRecord transactionHistory[MAX_TRANSACTIONS];
int transactionCount = 0;

// Function prototypes
void displayAvailableCars(const Vehicle cars[], int size);
void rentCar(Vehicle cars[], int size);
void returnCar(Vehicle cars[], int size);
void displayTransactions();
void printHeader(const string& title);

int main() {
    Vehicle rentalFleet[MAX_VEHICLES] = {
        {101, "BYD eMax 7", "6-7 Seats (Electric MPV)", 4500.0, true, {"", "", 0, 0.0, false}},
        {102, "Toyota Corolla", "5/4 Seats (Sedan)", 2500.0, true, {"", "", 0, 0.0, false}},
        {103, "Nissan Pathfinder", "8 Seats (Camp SUV)", 5500.0, true, {"", "", 0, 0.0, false}},
        {104, "Toyota Vios", "5 Seats (Compact Sedan)", 1800.0, true, {"", "", 0, 0.0, false}},
        {105, "Mini Cooper", "4 Seats (Hatchback)", 5000.0, true, {"", "", 0, 0.0, false}}
    };

    int choice = 0;

    do {
        cout << "\n";
        cout << "========================================================\n";
        cout << "           CAR RENTAL MANAGEMENT SYSTEM                 \n";
        cout << "========================================================\n";
        cout << " [1] View Available Cars & Seating\n";
        cout << " [2] Rent a Car\n";
        cout << " [3] Return a Car (Update Status)\n";
        cout << " [4] View Transaction History\n";
        cout << " [5] Exit\n";
        cout << "========================================================\n";
        cout << "Enter your choice (1-5): ";

        if (!(cin >> choice)) {
            cout << "\n[!] Invalid input! Please enter a number from 1 to 5.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                displayAvailableCars(rentalFleet, MAX_VEHICLES);
                break;
            case 2:
                rentCar(rentalFleet, MAX_VEHICLES);
                break;
            case 3:
                returnCar(rentalFleet, MAX_VEHICLES);
                break;
            case 4:
                displayTransactions();
                break;
            case 5:
                cout << "\nThank you for using the Car Rental System. Goodbye!\n";
                break;
            default:
                cout << "\n[!] Invalid selection! Please choose between 1 and 5.\n";
        }
    } while (choice != 5);

    return 0;
}

// Helper function to print headers
void printHeader(const string& title) {
    cout << "\n========================================================\n";
    cout << " " << title << "\n";
    cout << "========================================================\n";
}

// Display available and rented vehicles in a table
void displayAvailableCars(const Vehicle cars[], int size) {
    printHeader("                 AVAILABLE VEHICLES                   ");
    cout << left << setw(6) << "ID" 
         << setw(20) << "Model" 
         << setw(28) << "Configuration" 
         << setw(15) << "Daily Rate" 
         << "Status\n";
    cout << "--------------------------------------------------------\n";

    for (int i = 0; i < size; i++) {
        cout << left << setw(6) << cars[i].id 
             << setw(20) << cars[i].model 
             << setw(28) << cars[i].category 
             << "PHP " << setw(11) << fixed << setprecision(2) << cars[i].dailyRate
             << (cars[i].isAvailable ? "[AVAILABLE]" : "[RENTED]")  
             << "\n";
    }
    cout << "--------------------------------------------------------\n";
}

// Rent a vehicle with complete input validations
void rentCar(Vehicle cars[], int size) {
    if (transactionCount >= MAX_TRANSACTIONS) {
        cout << "\n[!] Transaction history is full!\n";
        return;
    }

    int targetId;
    int selectedIndex = -1;

    displayAvailableCars(cars, size);

    while (selectedIndex == -1) {
        cout << "\nEnter the Vehicle ID you want to rent: ";

        if (!(cin >> targetId)) {
            cout << "\n[!] Invalid Vehicle ID! Please enter numbers only.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        cin.ignore(1000, '\n');

        for (int i = 0; i < size; i++) {
            if (cars[i].id == targetId) {
                selectedIndex = i;
                break;
            }
        }

        if (selectedIndex == -1) {
            cout << "\n[!] Vehicle not found! Please enter an existing ID.\n";
        }
    }

    int i = selectedIndex;

    if (!cars[i].isAvailable) {
        cout << "\n[!] Error: This vehicle is currently rented out!\n";
        return;
    }

    string name;
    string phone;
    int days;

    // Validate customer name (allows spaces, letters, hyphens, apostrophes)
    while (true) {
        cout << "Enter Customer Name: ";
        getline(cin, name);

        bool validName = !name.empty();
        bool hasLetter = false;

        for (size_t j = 0; j < name.length(); j++) {
            unsigned char ch = static_cast<unsigned char>(name[j]);
            if (isalpha(ch)) {
                hasLetter = true;
            } else if (name[j] != ' ' && name[j] != '-' && name[j] != '\'') {
                validName = false;
                break;
            }
        }

        if (hasLetter && validName) {
            break;
        }

        cout << "[!] Invalid name! Use letters, spaces, hyphens, or apostrophes only.\n\n";
    }

    // Capitalize the first letter of each word in the name
    bool newWord = true;
    for (size_t j = 0; j < name.length(); j++) {
        unsigned char ch = static_cast<unsigned char>(name[j]);
        if (name[j] == ' ') {
            newWord = true;
        } else if (newWord) {
            name[j] = static_cast<char>(toupper(ch));
            newWord = false;
        }
    }

    // Validate contact number
    while (true) {
        cout << "Enter Contact Number: ";
        cin >> phone;

        bool validPhone = !phone.empty();
        for (size_t j = 0; j < phone.length(); j++) {
            if (!isdigit(static_cast<unsigned char>(phone[j]))) {
                validPhone = false;
                break;
            }
        }

        if (validPhone) {
            break;
        }

        cout << "[!] Invalid contact number! Do not include spaces or symbols.\n\n";
    }

    // Validate rental duration
    while (true) {
        cout << "Enter Rental Duration (in days): ";
        if (!(cin >> days)) {
            cout << "[!] Invalid input! Please enter a whole number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');

        if (days <= 0) {
            cout << "[!] Rental duration must be at least 1 day.\n\n";
            continue;
        }
        break;
    }

    // Save transaction info
    cars[i].currentRecord.customerName = name;
    cars[i].currentRecord.customerPhone = phone;
    cars[i].currentRecord.rentedDays = days;
    cars[i].currentRecord.totalFee = cars[i].dailyRate * days;

    // Update status
    cars[i].isAvailable = false;
    cars[i].currentRecord.isActive = true;

    // Save a separate copy of each rental transaction
    transactionHistory[transactionCount].vehicleId = cars[i].id;
    transactionHistory[transactionCount].vehicleModel = cars[i].model;
    transactionHistory[transactionCount].record = cars[i].currentRecord;
    transactionCount++;

    // Success summary
    printHeader("                TRANSACTION SUCCESSFUL                 ");
    cout << "Customer Name    : " << cars[i].currentRecord.customerName << "\n";
    cout << "Contact Number   : " << cars[i].currentRecord.customerPhone << "\n";
    cout << "Vehicle Rented   : " << cars[i].model << " (" << cars[i].category << ")\n";
    cout << "Rental Duration  : " << days << " day(s)\n";
    cout << "Daily Rate       : PHP " << fixed << setprecision(2) << cars[i].dailyRate << "\n";
    cout << "Total Rental Fee : PHP " << cars[i].currentRecord.totalFee << "\n";
    cout << "========================================================\n";
}

// Return a vehicle
void returnCar(Vehicle cars[], int size) {
    int targetId;
    int selectedIndex = -1;

    printHeader("VEHICLE RETURN PROCESS");

    while (selectedIndex == -1) {
        cout << "Enter the Vehicle ID being returned: ";

        if (!(cin >> targetId)) {
            cout << "\n[!] Invalid Vehicle ID! Please enter numbers only.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        cin.ignore(1000, '\n');

        for (int i = 0; i < size; i++) {
            if (cars[i].id == targetId) {
                selectedIndex = i;
                break;
            }
        }

        if (selectedIndex == -1) {
            cout << "\n[!] Vehicle not found! Please check the ID.\n";
        }
    }

    int i = selectedIndex;

    if (cars[i].isAvailable) {
        cout << "\n[!] Notice: This vehicle is already marked as available.\n";
        return;
    }

    cars[i].isAvailable = true;
    cars[i].currentRecord.isActive = false;

    // Update the active transaction in the history array
    for (int j = 0; j < transactionCount; j++) {
        if (transactionHistory[j].vehicleId == targetId &&
            transactionHistory[j].record.isActive) {
            transactionHistory[j].record.isActive = false;
            break;
        }
    }

    cout << "\n[✔] Success! Vehicle [" << cars[i].model << "] has been returned and is now AVAILABLE.\n";
}

// Display transaction history
void displayTransactions() {
    cout << "\n------ TRANSACTION RECORDS -------\n";

    if (transactionCount == 0) {
        cout << "No transaction history recorded yet.\n";
        return;
    }

    for (int i = 0; i < transactionCount; i++) {
        cout << "Transaction #" << i + 1
             << " | Customer: " << transactionHistory[i].record.customerName
             << " | Contact: " << transactionHistory[i].record.customerPhone
             << " | Car: " << transactionHistory[i].vehicleModel
             << " | Days: " << transactionHistory[i].record.rentedDays
             << " | Fee: PHP " << fixed << setprecision(2)
             << transactionHistory[i].record.totalFee
             << " | Status: " << (transactionHistory[i].record.isActive ? "ACTIVE RENTAL" : "RETURNED") << endl;
    }

    cout << "Total Transactions: " << transactionCount << "\n";
}

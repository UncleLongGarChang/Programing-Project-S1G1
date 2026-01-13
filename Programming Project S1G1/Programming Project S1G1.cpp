#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <thread> // for sleep command
#include <chrono> // for sleep command

using namespace std;
using namespace std::chrono_literals; // For usage of ms, s

// Define structure for client
struct Client {
    string name;
    string carPlate;
    string carModel;
    string packageName;
    double price;
    double discount;
    double finalTotal;
};

// --- FUNCTION PROTOTYPES ---
void getPackagePrice(int choice, double& currentPrice);
void calculateDiscount(bool isMember, double price, double& discountAmt);
void computeAmounts(bool isMember, double price, double& discount, double& finalTotal);
void displaySummary(const Client& a);
void CarWashAnimation();
void getValidatedChoice(int min, int max, int& input);
void processPayment(double finalTotal);
void viewHistory();

int main() {
    char again;
    const int MAX_CUSTOMERS = 100;
    Client allClients[MAX_CUSTOMERS];
    int clientCount = 0;

    cout << fixed << setprecision(2);

    do {
        int choice;   // Package selection
        Client a;     // Current customer
        char member;  // Membership status

        cout << "====================================" << endl;
        cout << "           UTeM CAR WASH            " << endl;
        cout << "====================================" << endl;
        cout << "\n   --- WASH PACKAGES ---" << endl;
        cout << "   1. Regular Wash       (RM12)" << endl;
        cout << "   2. Deluxe (Wax)       (RM25)" << endl;
        cout << "   3. Ultimate (Ceramic) (RM40)" << endl;
        cout << "   4. CANCEL / EXIT" << endl;
        cout << "   5. VIEW HISTORY (Read File)" << endl;
        cout << "====================================" << endl;
        cout << "ENTER SELECTION (1-5): ";

        getValidatedChoice(1, 5, choice);

        if (choice == 4) {
            break;
        }

        if (choice == 5) {
            viewHistory();
            cout << "\nPress Enter to return to menu...";
            cin.ignore(10000, '\n');
            cin.get();
            again = 'Y';
            continue;
        }

        cin.ignore(10000, '\n');

        // Input customer info
        cout << "\n--- Customer Details ---" << endl;
        cout << "Enter Name: ";
        getline(cin, a.name);

        cout << "Enter Car Plate: ";
        getline(cin, a.carPlate);

        cout << "Enter Car Model: ";
        getline(cin, a.carModel);

        // Ask for membership
        cout << "Do you have a membership? (Y/N): ";
        cin >> member;
        bool isMember = (member == 'Y' || member == 'y');

        cin.ignore(10000, '\n');

        // Assign package
        getPackagePrice(choice, a.price);

        if (choice == 1) {
            a.packageName = "Regular Wash";
        }
        else if (choice == 2) {
            a.packageName = "Deluxe (Wax)";
        }
        else {
            a.packageName = "Ultimate (Ceramic)";
        }

        // Compute discount and final total
        computeAmounts(isMember, a.price, a.discount, a.finalTotal);

        // Store customer info in Array
        if (clientCount < MAX_CUSTOMERS) {
            allClients[clientCount] = a;
            clientCount++;
        }
        else {
            cout << "Storage full! Cannot save this record to history." << endl;
        }

        // Display receipt and SAVE TO FILE
        displaySummary(a);

        // Payment
        processPayment(a.finalTotal);

        // Car wash animation
        CarWashAnimation();

        // Ask for customer
        cout << "\nNext customer? (Y/N): ";
        cin >> again;
        cin.ignore(10000, '\n');

    } while (again == 'Y' || again == 'y');

    // Display session summary
    if (clientCount > 0) {
        double grandTotal = 0;
        cout << "\n==================== CURRENT SESSION SUMMARY ====================\n";
        for (int i = 0; i < clientCount; ++i) {
            cout << "Customer " << i + 1 << ":\n";
            // We just print basic info here to save screen space
            cout << "Name: " << allClients[i].name << " | Total: RM" << allClients[i].finalTotal << endl;
            grandTotal += allClients[i].finalTotal;
        }
        cout << "-----------------------------------------------------------------\n";
        cout << "Grand Total (Current Session): RM" << grandTotal << endl;
        cout << "=================================================================\n";
    }

    return 0;
}



// Function definitions
void viewHistory() {
    ifstream inFile("CustomerInfo.txt");

    if (!inFile) {
        cout << "\n[!] No history file found. (Try adding a customer first!)\n";
        return;
    }

    cout << "\n================ FILE HISTORY START ================" << endl;
    string line;
    while (getline(inFile, line)) {
        cout << line << endl;
    }
    cout << "================= FILE HISTORY END ==================" << endl;

    inFile.close();
}

void getValidatedChoice(int min, int max, int& input) {
    while (true) {
        cin >> input;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Enter a number between " << min << " and " << max << ": ";
            continue;
        }

        if (input < min || input > max) {
            cout << "Invalid choice! Enter a number between " << min << " and " << max << ": ";
            continue;
        }

        break;
    }
}

void getPackagePrice(int choice, double& currentPrice) {
    if (choice == 1) {
        currentPrice = 12.0;
    }
    else if (choice == 2) {
        currentPrice = 25.0;
    }
    else if (choice == 3) {
        currentPrice = 40.0;
    }
    else {
        currentPrice = 0.0;
    }
}

void calculateDiscount(bool isMember, double price, double& discountAmt) {
    if (isMember) {
        discountAmt = price * 0.10; // 10% discount
    }
    else {
        discountAmt = 0.0;
    }
}

void computeAmounts(bool isMember, double price, double& discount, double& finalTotal) {
    calculateDiscount(isMember, price, discount);
    finalTotal = price - discount;
}

// Display receipt and WRITE to file
void displaySummary(const Client& a) {
    double discountRate = 0.0;
    if (a.price > 0) {
        discountRate = (a.discount / a.price) * 100;
    }

    cout << "\n========== RECEIPT ==========" << endl;
    cout << "Customer : " << a.name << endl;
    cout << "Car Plate: " << a.carPlate << endl;
    cout << "Car Model: " << a.carModel << endl;
    cout << "Package  : " << a.packageName << endl;
    cout << "Price    : RM" << a.price << endl;
    cout << "Discount(" << discountRate << "%) : RM" << a.discount << endl;
    cout << "Total    : RM" << a.finalTotal << endl;
    cout << "=============================" << endl;

    // Save to file (ofstream)
    ofstream outFile("CustomerInfo.txt", ios::app);
    if (outFile.is_open()) {
        outFile << "====================================" << endl;
        outFile << "Customer: " << a.name << endl;
        outFile << "Car Plate: " << a.carPlate << endl;
        outFile << "Car Model: " << a.carModel << endl;
        outFile << "Package: " << a.packageName << endl;
        outFile << "Price: RM" << a.price << endl;
        outFile << "Discount(" << discountRate << "%) : RM" << a.discount << endl;
        outFile << "Total Price: RM" << a.finalTotal << endl;
        outFile << "====================================" << endl;
        outFile.close();
    }
}

void CarWashAnimation() {
    cout << "Refilling water " << endl;
    for (int a = 0; a < 5; a++) {
        this_thread::sleep_for(1s);
        cout << "." << flush;
    }

    char bubbles[] = { 'o','O' };
    for (int a = 0; a < 20; a++) {
        this_thread::sleep_for(300ms);
        cout << "\r " << bubbles[a % 2] << " " << bubbles[a % 2]
            << " Applying soap "
            << bubbles[a % 2] << " " << bubbles[a % 2] << flush;
    }

    char brush[] = { '|','/','-','\\' };
    for (int a = 0; a < 20; a++) {
        this_thread::sleep_for(300ms);
        cout << "\r    " << brush[a % 4] << " Scrubbing car " << brush[a % 4] << "    " << flush;
    }

    cout << "\nWash Complete!" << endl;
}

void processPayment(double finalTotal) {
    double paidAmount;

    cout << "\n========== PAYMENT ==========" << endl;
    cout << "Total to pay: RM" << finalTotal << endl;

    while (true) {
        cout << "Enter cash amount: RM";
        cin >> paidAmount;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        if (paidAmount < finalTotal) {
            cout << "Insufficient amount! Please pay at least RM"
                << finalTotal << endl;
        }
        else {
            break;
        }
    }

    double balance = paidAmount - finalTotal;

    cout << "Payment received: RM" << paidAmount << endl;
    cout << "Balance: RM" << balance << endl;
    cout << "Payment successful." << endl;
    cout << "=============================" << endl;
}
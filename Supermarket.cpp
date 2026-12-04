// Mini Supermarket Billing System
// Console application - C++ (Visual Studio)

#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;

// ---------- Constants ----------
const int PRODUCT_COUNT = 8;
const double TAX_RATE = 0.14;              // 14% tax
const double DISCOUNT_RATE = 0.10;         // 10% discount
const double EXTRA_MEMBER_DISCOUNT = 0.05; // extra 5% for members on big orders
const double DISCOUNT_THRESHOLD = 500.0;   // discount starts at this subtotal
const double BIG_ORDER_THRESHOLD = 1000.0; // big order limit

// ---------- Products (parallel arrays) ----------
string productNames[PRODUCT_COUNT] = {
    "Rice (1kg)", "Sugar (1kg)", "Cooking Oil (1L)", "Milk (1L)",
    "Eggs (dozen)", "Tea (box)", "Pasta (pack)", "Cheese (500g)"
};
double productPrices[PRODUCT_COUNT] = {
    35.0, 30.0, 85.0, 25.0, 60.0, 70.0, 15.0, 95.0
};

// Quantity of each product in the current invoice
int cartQty[PRODUCT_COUNT] = { 0 };

// ---------- Helper: read an integer safely ----------
int readInt(const string& prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please enter a number: ";
    }
    return value;
}

// ---------- Helper: read a double safely ----------
double readDouble(const string& prompt) {
    double value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please enter a number: ";
    }
    return value;
}

// ---------- Display functions ----------
void showWelcome() {
    cout << "=====================================\n";
    cout << "   Welcome to Mini Supermarket Billing\n";
    cout << "=====================================\n";
}

void showMenu() {
    cout << "\n------------- MAIN MENU -------------\n";
    cout << "1. Show products and prices\n";
    cout << "2. Add products to invoice\n";
    cout << "3. View current invoice\n";
    cout << "4. Checkout (discount, tax, payment)\n";
    cout << "5. Exit\n";
    cout << "-------------------------------------\n";
}

void showProducts() {
    cout << "\n No.  Product                 Price (EGP)\n";
    cout << "-------------------------------------------\n";
    for (int i = 0; i < PRODUCT_COUNT; i++) {
        cout << " " << (i + 1) << "    " << left << setw(22) << productNames[i]
             << right << setw(8) << fixed << setprecision(2) << productPrices[i] << "\n";
    }
}

// ---------- Calculations ----------
double calculateSubtotal() {
    double subtotal = 0.0;
    for (int i = 0; i < PRODUCT_COUNT; i++) {
        subtotal += productPrices[i] * cartQty[i];   // price x quantity
    }
    return subtotal;
}

void showInvoice() {
    double subtotal = calculateSubtotal();
    if (subtotal == 0.0) {
        cout << "\nYour invoice is empty. Add products first.\n";
        return;
    }
    cout << "\n---------------- INVOICE ----------------\n";
    cout << left << setw(22) << "Product" << setw(6) << "Qty"
         << setw(10) << "Price" << "Total\n";
    for (int i = 0; i < PRODUCT_COUNT; i++) {
        if (cartQty[i] > 0) {
            cout << left << setw(22) << productNames[i] << setw(6) << cartQty[i]
                 << setw(10) << fixed << setprecision(2) << productPrices[i]
                 << productPrices[i] * cartQty[i] << "\n";
        }
    }
    cout << "-----------------------------------------\n";
    cout << "Subtotal: " << fixed << setprecision(2) << subtotal << " EGP\n";
}

// ---------- Add products to the invoice ----------
void addProducts() {
    int count = readInt("\nHow many different products do you want to add? ");
    while (count <= 0 || count > PRODUCT_COUNT) {          // validation 1
        cout << "Please enter a number between 1 and " << PRODUCT_COUNT << ".\n";
        count = readInt("How many different products do you want to add? ");
    }

    for (int i = 1; i <= count; i++) {                      // for loop
        cout << "\nProduct " << i << " of " << count << "\n";

        int id = readInt("Enter product number: ");
        while (id < 1 || id > PRODUCT_COUNT) {              // validation 2
            cout << "Invalid product number! Choose from 1 to " << PRODUCT_COUNT << ".\n";
            id = readInt("Enter product number: ");
        }

        int qty = readInt("Enter quantity: ");
        while (qty <= 0) {                                  // validation 3
            cout << "Quantity must be greater than zero!\n";
            qty = readInt("Enter quantity: ");
        }

        cartQty[id - 1] += qty;
        cout << "Added " << qty << " x " << productNames[id - 1] << "\n";
    }
}

// ---------- Checkout ----------
void checkout() {
    double subtotal = calculateSubtotal();
    if (subtotal == 0.0) {
        cout << "\nNothing to checkout. Your invoice is empty.\n";
        return;
    }

    showInvoice();

    // Membership card question (validated)
    char answer;
    bool hasMembership = false;
    cout << "\nDo you have a membership card? (y/n): ";
    cin >> answer;
    while (answer != 'y' && answer != 'Y' && answer != 'n' && answer != 'N') {
        cout << "Invalid answer! Enter y or n: ";
        cin >> answer;
    }
    if (answer == 'y' || answer == 'Y') {
        hasMembership = true;
    }

    // ----- Discount decisions -----
    double discountRate = 0.0;
    string discountMessage = "No discount applied.";

    // Decision 1: compound condition using ||
    if (subtotal >= DISCOUNT_THRESHOLD || hasMembership) {
        discountRate = DISCOUNT_RATE;
        discountMessage = "10% discount applied.";

        // Nested if
        if (subtotal >= BIG_ORDER_THRESHOLD) {
            if (hasMembership) {
                discountRate += EXTRA_MEMBER_DISCOUNT;
                discountMessage = "15% discount applied (big order + member).";
            }
            else {
                discountMessage = "10% discount applied (big order).";
            }
        }
    }

    // Decision 2: using ! operator
    bool noDiscount = !(discountRate > 0.0);
    if (noDiscount) {
        double needed = DISCOUNT_THRESHOLD - subtotal;
        cout << "\nTip: add " << fixed << setprecision(2) << needed
             << " EGP more to get a discount!\n";
    }

    // ----- Calculations -----
    double discountAmount = subtotal * discountRate;
    double afterDiscount = subtotal - discountAmount;
    double taxAmount = afterDiscount * TAX_RATE;
    double netTotal = afterDiscount + taxAmount;

    cout << "\n------------- FINAL BILL -------------\n";
    cout << fixed << setprecision(2);
    cout << "Subtotal      : " << subtotal << " EGP\n";
    cout << "Discount      : -" << discountAmount << " EGP  (" << discountMessage << ")\n";
    cout << "Tax (14%)     : +" << taxAmount << " EGP\n";
    cout << "Net Total     : " << netTotal << " EGP\n";
    cout << "--------------------------------------\n";

    // ----- Payment (do-while until enough money or cancel) -----
    double paid;
    bool paymentDone = false;
    do {
        paid = readDouble("Enter amount paid (0 to cancel): ");
        if (paid < 0) {                                     // validation 4
            cout << "Amount cannot be negative!\n";
        }
        else if (paid == 0) {
            cout << "\nPayment cancelled. Your invoice is still saved.\n";
            return;
        }
        else if (paid < netTotal) {
            cout << "Insufficient amount! You still need "
                 << (netTotal - paid) << " EGP.\n";
        }
        else {
            paymentDone = true;
        }
    } while (!paymentDone);

    cout << "\nPayment successful!\n";
    cout << "Change: " << (paid - netTotal) << " EGP\n";
    cout << "Thank you for shopping with us!\n";

    // Clear the invoice for the next customer
    for (int i = 0; i < PRODUCT_COUNT; i++) {
        cartQty[i] = 0;
    }
}

// ---------- Main ----------
int main() {
    int choice;
    showWelcome();

    do {
        showMenu();
        choice = readInt("Enter your choice (1-5): ");

        switch (choice) {
        case 1:
            showProducts();
            break;
        case 2:
            showProducts();
            addProducts();
            break;
        case 3:
            showInvoice();
            break;
        case 4:
            checkout();
            break;
        case 5:
            cout << "\nGoodbye! Have a nice day.\n";
            break;
        default:
            cout << "\nInvalid choice! Please enter a number from 1 to 5.\n";
        }
    } while (choice != 5);

    return 0;
}

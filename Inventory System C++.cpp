#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// --- COLOR CODES ---
const string RESET = "\033[0m";
const string RED = "\033[31m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string BLUE = "\033[34m";
const string MAGENTA = "\033[35m";
const string CYAN = "\033[36m";

// --- Data Structure ---
struct Fruit {
    int id;
    string name;
    double price;
    int stock;
    string color;
};

// --- Global Variables ---
vector<Fruit> inventory;
vector<Fruit> cart;
bool hasPurchased = false;

// --- Function Prototypes ---
void initializeInventory();
void displayMenu();
void addToCart();
void viewCart();
void checkout();

int main() {
    initializeInventory();

    int choice;
    bool isRunning = true;

    while (isRunning) {
        cout << "\n=========================================\n";
        // Title is CYAN only
        cout << CYAN << "       ADRIAN'S FRESH FRUITS SHOP       " << RESET << "\n";
        cout << "=========================================\n";
        cout << " [1] Fruits List\n";
        cout << " [2] Buy\n";
        cout << " [3] My Cart\n";
        cout << " [4] Checkout & Pay\n";
        cout << " [5] Exit\n";
        cout << "=========================================\n";
        cout << " Enter selection: ";

        if (!(cin >> choice)) {
            cout << "\n Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
        case 1:
            displayMenu();
            break;
        case 2:
            addToCart();
            break;
        case 3:
            viewCart();
            break;
        case 4:
            checkout();
            break;
        case 5:
            if (hasPurchased) {
                cout << "\n============================================\n";
                cout << GREEN << "        THANK YOU FOR PURCHASING! " << RESET << "\n";
                cout << "     We hope you enjoy your fruits.\n";
                cout << "============================================\n";
            }
            else {
                cout << "\n============================================\n";
                cout << "          NO PURCHASE MADE TODAY. \n";
                cout << "     Thank you for checking our fruits!\n";
                cout << "============================================\n";
            }
            isRunning = false;
            break;
        default:
            cout << "\n Invalid choice. Please try again.\n";
        }
    }

    return 0;
}

// --- Function Implementations ---

void initializeInventory() {
    inventory.push_back({ 1, "Apple",      80.00, 100, RED });
    inventory.push_back({ 2, "Banana",     60.00, 150, YELLOW });
    inventory.push_back({ 3, "Mango",     120.00,  50, YELLOW });
    inventory.push_back({ 4, "Watermelon", 40.00,  30, GREEN });
    inventory.push_back({ 5, "Grapes",    200.00,  20, MAGENTA });
}

void displayMenu() {
    cout << "\n--- FRUITS PRICE LIST ---\n";
    cout << left << setw(5) << "ID"
        << setw(15) << "Fruit"
        << setw(16) << "Price (PHP/Kg)"
        << "Stock (Kg)" << endl;
    cout << "--------------------------------------------------------\n";

    for (const auto& item : inventory) {
        cout << left << setw(5) << item.id
            << item.color << setw(15) << item.name << RESET
            << setw(16) << fixed << setprecision(2) << item.price
            << item.stock << endl;
    }
}

void addToCart() {
    displayMenu();

    int targetID;
    int quantity;
    bool found = false;

    cout << "\n Enter the ID of the fruit to buy: ";
    if (!(cin >> targetID)) {
        cout << " Invalid ID format.\n";
        cin.clear(); cin.ignore(1000, '\n');
        return;
    }

    for (int i = 0; i < inventory.size(); i++) {
        if (inventory[i].id == targetID) {
            found = true;

            cout << " Selected: " << inventory[i].color << inventory[i].name << RESET
                << " | Available: " << inventory[i].stock << "kg\n";
            cout << " Enter quantity (kg): ";
            cin >> quantity;

            if (quantity <= 0) {
                cout << " Error: Quantity must be greater than 0.\n";
            }
            else if (quantity > inventory[i].stock) {
                cout << " Error: Not enough stock! We only have " << inventory[i].stock << "kg left.\n";
            }
            else {
                inventory[i].stock -= quantity;

                Fruit order = inventory[i];
                order.stock = quantity;
                cart.push_back(order);

                cout << " Success! Added " << quantity << "kg of ";
                cout << inventory[i].color << inventory[i].name << RESET << " to cart.\n";
            }
            break;
        }
    }

    if (!found) {
        cout << " Error: Item with ID " << targetID << " does not exist.\n";
    }
}

void viewCart() {
    if (cart.empty()) {
        cout << "\n [Cart is currently empty]\n";
        return;
    }

    cout << "\n--- YOUR CART ---\n";
    cout << left << setw(20) << "Item"
        << setw(10) << "Qty(kg)"
        << "Subtotal" << endl;
    cout << "--------------------------------------\n";

    double total = 0;

    for (const auto& item : cart) {
        double subtotal = item.price * item.stock;
        total += subtotal;

        cout << left << item.color << setw(20) << item.name << RESET
            << setw(10) << item.stock
            << fixed << setprecision(2) << subtotal << " PHP" << endl;
    }
    cout << "--------------------------------------\n";
    // Fixed syntax error here
    cout << CYAN << " CURRENT TOTAL: " << total << " PHP " << RESET << "\n";
}

void checkout() {
    if (cart.empty()) {
        cout << "\n Your cart is empty! Go buy something first.\n";
        return;
    }

    cout << "\n\n============= OFFICIAL RECEIPT =============\n";
    cout << left << setw(20) << "Item" << setw(10) << "Qty(Kg)" << "Subtotal" << endl;
    cout << "--------------------------------------------\n";

    double grandTotal = 0.0;

    for (const auto& item : cart) {
        double subtotal = item.price * item.stock;
        grandTotal += subtotal;

        cout << left << item.color << setw(20) << item.name << RESET
            << setw(10) << item.stock
            << fixed << setprecision(2) << subtotal << " PHP" << endl;
    }

    cout << "--------------------------------------------\n";
    
    cout << CYAN << " TOTAL AMOUNT DUE: " << grandTotal << " PHP" << RESET << "\n";
    cout << "============================================\n";

    hasPurchased = true;

    cart.clear();
    cout << GREEN << " Thank you for your purchase!" << RESET << "\n";
}
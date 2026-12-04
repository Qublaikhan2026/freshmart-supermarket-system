\
#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <fstream>   // NEW: File Handling ke liye

using namespace std;

// Screen par pause lagane ke liye chota sa helper function
void waitForKey() {
    cout << "\nPress Enter to return to Main Menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// 1. ENCAPSULATION: Item Class
class Item {
private:
    int id;
    string name;
    double price;
    int quantity;

public:
    Item(int i, string n, double p, int q) {
        id = i;
        name = n;
        price = p;
        quantity = q;
    }

    int getId() { return id; }
    string getName() { return name; }
    double getPrice() { return price; }
    int getQuantity() { return quantity; }

    void reduceQuantity(int q) {
        quantity -= q;
    }

    void display() {
        cout << "ID: " << id << " | Name: " << name
             << " | Price: $" << price << " | Stock: " << quantity << endl;
    }
};

// ---------- NEW: FILE HANDLING ----------
// Inventory ko file me save karna
void saveToFile(vector<Item>& inventory) {
    ofstream file("products.txt");
    for (size_t i = 0; i < inventory.size(); i++) {
        file << inventory[i].getId() << " "
             << inventory[i].getName() << " "
             << inventory[i].getPrice() << " "
             << inventory[i].getQuantity() << endl;
    }
    file.close();
}

// File se inventory load karna (file na ho to false return karta hai)
bool loadFromFile(vector<Item>& inventory) {
    ifstream file("products.txt");
    if (!file) return false;

    int id, qty;
    string name;
    double price;
    while (file >> id >> name >> price >> qty) {
        inventory.push_back(Item(id, name, price, qty));
    }
    file.close();
    return true;
}

// 2. POLYMORPHISM & ABSTRACTION: Payment Classes
class Payment {
public:
    virtual void processPayment(double amount) = 0;
    virtual ~Payment() {}
};

class CashPayment : public Payment {
public:
    void processPayment(double amount) override {
        cout << "Paid $" << amount << " via Cash successfully!\n";
    }
};

class CardPayment : public Payment {
public:
    void processPayment(double amount) override {
        cout << "Paid $" << amount << " via Card successfully!\n";
    }
};

// 3. INHERITANCE: User & Admin Classes
class User {
protected:
    string name;
public:
    User(string n) { name = n; }
};

class Admin : public User {
public:
    Admin(string n) : User(n) {}

    void addProduct(vector<Item>& inventory) {
        int id, qty;
        string pName;
        double price;

        cout << "\n--- Add New Product ---\n";
        cout << "Enter Product ID: "; cin >> id;
        cout << "Enter Product Name: "; cin >> pName;
        cout << "Enter Price: "; cin >> price;
        cout << "Enter Quantity: "; cin >> qty;

        inventory.push_back(Item(id, pName, price, qty));
        saveToFile(inventory);   // NEW: file me save
        cout << "Product added and saved in file successfully!\n";
    }

    // NEW: Poora product (ID ke sath) delete karne ka function
    void deleteProduct(vector<Item>& inventory) {
        int id;

        cout << "\n--- Delete Product ---\n";
        cout << "Enter Product ID to Delete: "; cin >> id;

        bool found = false;
        for (size_t i = 0; i < inventory.size(); i++) {
            if (inventory[i].getId() == id) {
                found = true;
                inventory.erase(inventory.begin() + i);   // product list se hata do
                saveToFile(inventory);                    // file me bhi update
                cout << "Product deleted successfully!\n";
                break;
            }
        }
        if (!found) cout << "Product ID not found!\n";
    }
};

// 4. MAIN PROGRAM & WORKFLOW
int main() {
    vector<Item> storeInventory;

    // NEW: Pehle file se load karo, file na ho to sample products
    if (!loadFromFile(storeInventory)) {
        storeInventory.push_back(Item(101, "Milk", 2.5, 20));
        storeInventory.push_back(Item(102, "Bread", 1.5, 15));
        saveToFile(storeInventory);
    }

    Admin admin("Qublai");
    int choice;

    while (true) {
        cout << "\n====================================\n";
        cout << "   SUPERMARKET MANAGEMENT SYSTEM    \n";
        cout << "====================================\n";
        cout << "1. View Products\n";
        cout << "2. Add Product (Admin)\n";
        cout << "3. Buy Product & Bill (Cashier)\n";
        cout << "4. Delete Product (Admin)\n";
        cout << "5. Exit\n";
        cout << "Enter choice (1-5): ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number between 1 and 5.\n";
            continue;
        }

        // OPTION 1: VIEW PRODUCTS
        if (choice == 1) {
            cout << "\n--- Current Stock ---\n";
            if(storeInventory.empty()) {
                cout << "No items available in store!\n";
            } else {
                for (size_t i = 0; i < storeInventory.size(); i++) {
                    storeInventory[i].display();
                }
            }
            waitForKey(); // Aage badhne se pehle ruka rahega
        }
        // OPTION 2: ADD PRODUCT
        else if (choice == 2) {
            admin.addProduct(storeInventory);
            waitForKey();
        }
        // OPTION 3: BUY PRODUCT
        else if (choice == 3) {
            int buyId, buyQty;
            cout << "\nEnter Product ID to Buy (e.g. 101): ";
            cin >> buyId;

            bool found = false;
            for (size_t i = 0; i < storeInventory.size(); i++) {
                if (storeInventory[i].getId() == buyId) {
                    found = true;
                    cout << "Enter Quantity: ";
                    cin >> buyQty;

                    if (buyQty <= storeInventory[i].getQuantity()) {
                        double total = storeInventory[i].getPrice() * buyQty;
                        storeInventory[i].reduceQuantity(buyQty);
                        saveToFile(storeInventory);   // NEW: stock file me update

                        cout << "\n--- Bill Generated ---\n";
                        cout << "Total Amount: $" << total << endl;

                        int pChoice;
                        cout << "Pay with (1: Cash, 2: Card): ";
                        cin >> pChoice;

                        Payment* pay;
                        if (pChoice == 1) pay = new CashPayment();
                        else pay = new CardPayment();

                        pay->processPayment(total);
                        delete pay;

                    } else {
                        cout << "Not enough stock available!\n";
                    }
                    break;
                }
            }
            if (!found) cout << "Product ID not found!\n";
            waitForKey();
        }
        // OPTION 4: DELETE PRODUCT (NEW)
        else if (choice == 4) {
            admin.deleteProduct(storeInventory);
            waitForKey();
        }
        // OPTION 5: EXIT
        else if (choice == 5) {
            saveToFile(storeInventory);
            cout << "Exiting system. Goodbye!\n";
            break;
        }
        else {
            cout << "Invalid choice! Please select options from 1 to 5.\n";
        }
    }

    return 0;
}

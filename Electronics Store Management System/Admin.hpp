#ifndef ADMIN_HPP
#define ADMIN_HPP

#include <iostream>
#include <string>
#include "HashTable.hpp"
#include "Product.hpp"
#include "Order.hpp"
using namespace std;

class Admin {
private:
    string adminId;
    string username;
    string password;
    bool loggedIn;
    int nextProductNumber;

    static void clearInputStream() {
        cin.clear();
        cin.ignore(10000, '\n');
    }

    static string readNonEmptyLine(const string& prompt) {
        string value;
        while (true) {
            cout << prompt;
            getline(cin >> ws, value);
            if (!value.empty()) {
                return value;
            }
            cout << "Input cannot be empty. Please try again.\n";
        }
    }

    static int readValidInt(const string& prompt, int minValue) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value && value >= minValue) {
                clearInputStream();
                return value;
            }
            cout << "Invalid input. Please enter an integer >= " << minValue << ".\n";
            clearInputStream();
        }
    }

    static double readValidDouble(const string& prompt, double minValue) {
        double value;
        while (true) {
            cout << prompt;
            if (cin >> value && value >= minValue) {
                clearInputStream();
                return value;
            }
            cout << "Invalid input. Please enter a number >= " << minValue << ".\n";
            clearInputStream();
        }
    }

    string generateProductId(HashTable<Product>& products, const string& prefix = "P") {
        if (nextProductNumber < 1) {
            nextProductNumber = 1;
        }
        string candidate;
        do {
            candidate = prefix + to_string(nextProductNumber++);
        } while (products.searchTable(candidate) != nullptr);
        return candidate;
    }

public:
    Admin(const string& id = "A1",
          const string& user = "admin",
          const string& pass = "123456789",
          int startProductNum = 1001)
        : adminId(id),
          username(user),
          password(pass),
          loggedIn(false),
          nextProductNumber(startProductNum) {}

    string getId() const { return adminId; }
    string getUsername() const { return username; }
    string getPassword() const { return password; }
    bool isLoggedIn() const { return loggedIn; }

    void display() const {
        cout << "Admin ID: " << adminId << " | Username: " << username << "\n";
    }

    static void loadInitialProducts(HashTable<Product>& products) {
        products.insertItem(Product("Television", "P1001", 13.0, 12, "Samsung", 12));
        products.insertItem(Product("Digital Camera", "P1002", 16.0, 19, "Sony", 6));
        products.insertItem(Product("Headphones", "P1003", 19.0, 26, "JoyRoom", 6));
        products.insertItem(Product("Bluetooth Speaker", "P1004", 22.0, 9, "JoyRoom", 3));
        products.insertItem(Product("Printer", "P1005", 25.0, 16, "Canon", 6));
        products.insertItem(Product("Tablet", "P1006", 28.0, 23, "APPLE", 12));
        products.insertItem(Product("Router", "P1007", 31.0, 6, "WE", 6));
        products.insertItem(Product("Monitor", "P1008", 34.0, 13, "DELL", 12));
        products.insertItem(Product("Projector", "P1009", 37.0, 20, "Sony", 6));
        products.insertItem(Product("Game Console", "P1010", 40.0, 27, "XBOX", 24));
        products.insertItem(Product("Keyboard", "P1011", 43.0, 10, "Logitech", 3));
        products.insertItem(Product("Power bank", "P1012", 46.0, 17, "Anker", 3));
    }

    // 8. Sign in: allow an authorized administrator to access the system.
    bool signIn() {
        const int maxAttempts = 5;
        for (int attempt = 1; attempt <= maxAttempts; attempt++) {
            string inputUser = readNonEmptyLine("Enter your username: ");
            string inputPass = readNonEmptyLine("Enter your password: ");

            if (inputUser == username && inputPass == password) {
                loggedIn = true;
                cout << "Login successful.\n";
                return true;
            }
            cout << "Invalid credentials. Attempts left: " << (maxAttempts - attempt) << "\n";
        }
        loggedIn = false;
        return false;
    }

    // 9. Display products: display all products, including those with zero stock.
    void displayProducts(const HashTable<Product>& products) const {
        cout << "\n--- All Products ---\n";
        if (products.isEmpty()) {
            cout << "No products available in the system.\n";
            return;
        }
        products.printTable();
    }

    // 10. Adjust product: modify product information using the product ID.
    void adjustProduct(HashTable<Product>& products) {
        cout << "\n--- Adjust Product ---\n";
        if (products.isEmpty()) {
            cout << "No products available in the system.\n";
            return;
        }

        string id = readNonEmptyLine("Enter the Product ID to adjust: ");
        Product* p = products.searchTable(id);
        if (p == nullptr) {
            cout << "Product '" << id << "' not found.\n";
            return;
        }

        cout << "Current product details:\n";
        p->display();

        cout << "What do you want to change?\n"
             << "1. Name\n"
             << "2. Brand\n"
             << "3. Price\n"
             << "4. Stock\n"
             << "5. Warranty Duration (months)\n";

        int field = readValidInt("Choice (1-5): ", 1);
        switch (field) {
            case 1: {
                string name = readNonEmptyLine("Enter new product name: ");
                p->setProductName(name);
                break;
            }
            case 2: {
                string brand = readNonEmptyLine("Enter new brand name: ");
                p->setProductBrand(brand);
                break;
            }
            case 3: {
                double price = readValidDouble("Enter new price: ", 0.0);
                p->setProductPrice(price);
                break;
            }
            case 4: {
                int stock = readValidInt("Enter new stock amount: ", 0);
                p->setProductStock(stock);
                break;
            }
            case 5: {
                int warranty = readValidInt("Enter new warranty duration (months): ", 0);
                p->setWarrantyDur(warranty);
                break;
            }
            default:
                cout << "Invalid choice.\n";
                return;
        }

        cout << "Updated product:\n";
        p->display();
    }

    // 11. Delete product: remove a product using its product ID.
    void deleteProduct(HashTable<Product>& products) {
        cout << "\n--- Delete Product ---\n";
        if (products.isEmpty()) {
            cout << "No products available in the system.\n";
            return;
        }

        string id = readNonEmptyLine("Enter Product ID to remove: ");
        if (products.removeItem(id)) {
            cout << "Product '" << id << "' has been deleted.\n";
        } else {
            cout << "Product '" << id << "' not found.\n";
        }
    }

    // 12. Add product: add a new product and automatically assign a new product ID.
    bool addProduct(HashTable<Product>& products, const string& idPrefix = "P") {
        cout << "\n--- Add New Product ---\n";
        string name = readNonEmptyLine("Enter product name: ");
        string brand = readNonEmptyLine("Enter product brand: ");
        double price = readValidDouble("Enter product price: ", 0.0);
        int stock = readValidInt("Enter initial stock quantity: ", 0);
        int warrantyDur = readValidInt("Enter warranty duration (months): ", 0);

        string newId = generateProductId(products, idPrefix);
        Product newProduct(name, newId, price, stock, brand, warrantyDur);

        if (products.insertItem(newProduct)) {
            cout << "Product added successfully! Assigned Product ID: " << newId << "\n";
            return true;
        }

        cout << "Failed to add product (duplicate or invalid ID: " << newId << ").\n";
        return false;
    }

    // 13. Low-stock report: display products whose stock is below a quantity specified by the Admin.
    void lowStockReport(const HashTable<Product>& products) const {
        cout << "\n--- Low-Stock Report ---\n";
        if (products.isEmpty()) {
            cout << "No products available in the system.\n";
            return;
        }

        int threshold = readValidInt("Enter stock threshold (displays products with stock < threshold): ", 0);
        cout << "Products with stock below " << threshold << ":\n";
        products.printLowStock(threshold);
    }

    // 14. Customer order report: display the number of orders made by a specific customer using customer ID.
    template <typename CustomerT>
    void customerOrderReport(HashTable<CustomerT>& customers,
                             const HashTable<Order>& orders) const {
        cout << "\n--- Customer Order Report ---\n";
        if (customers.isEmpty()) {
            cout << "No customers registered in the system.\n";
            return;
        }

        string custId = readNonEmptyLine("Enter Customer ID: ");
        if (customers.searchTable(custId) == nullptr) {
            cout << "Customer with ID '" << custId << "' was not found.\n";
            return;
        }

        int count = orders.orderAmt(custId);
        cout << "Customer '" << custId << "' has placed " << count
             << (count == 1 ? " order.\n" : " orders.\n");
    }

    // 15. Log out: return to the main menu.
    void logout() {
        loggedIn = false;
        cout << "Logged out of Admin account. Returning to main menu...\n";
    }
};

#endif

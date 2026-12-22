#ifndef ADMINPT2_HPP
#define ADMINPT2_HPP
#include <iostream>
#include <string>
#include "HashTable.hpp"
#include "Product.hpp"
#include "Customer.hpp"
#include "Order.hpp"
using namespace std;


namespace admin_pt2 {

    inline void clearInputStream() {
        cin.clear();
        cin.ignore(10000, '\n');
    }

    inline string readNonEmptyLine(const string& prompt) {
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

    inline int readValidInt(const string& prompt, int minValue) {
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

    inline double readValidDouble(const string& prompt, double minValue) {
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

    template <typename ProductT>
    inline void searchByBrand(const HashTable<ProductT>& products) {
        cout << "\n--- Search Products by Brand ---\n";
        if (products.isEmpty()) {
            cout << "No products available in the system.\n";
            return;
        }
        string brand = readNonEmptyLine("Enter brand name: ");
        if (!products.printByBrand(brand)) {
            cout << "No products found for brand \"" << brand << "\".\n";
        }
    }

    template <typename ProductT>
    inline string generateProductId(HashTable<ProductT>& products,
                                    int& nextProductNumber,
                                    const string& prefix = "P") {
        if (nextProductNumber < 1) {
            nextProductNumber = 1;
        }
        string candidate;
        do {
            candidate = prefix + to_string(nextProductNumber++);
        } while (products.searchTable(candidate) != nullptr);
        return candidate;
    }

    template <typename ProductT>
    inline bool addProduct(HashTable<ProductT>& products,
                           int& nextProductNumber,
                           const string& idPrefix = "P") {
        cout << "\n--- Add New Product ---\n";
        string name = readNonEmptyLine("Enter product name: ");
        string brand = readNonEmptyLine("Enter product brand: ");
        double price = readValidDouble("Enter product price: ", 0.0);
        int stock = readValidInt("Enter initial stock quantity: ", 0);
        int warrantyDur = readValidInt("Enter warranty duration (months): ", 0);

        string newId = generateProductId(products, nextProductNumber, idPrefix);
        ProductT newProduct(name, newId, price, stock, brand, warrantyDur);

        if (products.insertItem(newProduct)) {
            cout << "Product added successfully! Assigned Product ID: " << newId << "\n";
            return true;
        }

        cout << "Failed to add product (duplicate or invalid ID: " << newId << ").\n";
        return false;
    }

    template <typename ProductT>
    inline void lowStockReport(const HashTable<ProductT>& products) {
        cout << "\n--- Low-Stock Report ---\n";
        if (products.isEmpty()) {
            cout << "No products available in the system.\n";
            return;
        }

        int threshold = readValidInt("Enter stock threshold (displays products with stock < threshold): ", 0);
        cout << "Products with stock below " << threshold << ":\n";
        products.printLowStock(threshold);
    }

    template <typename CustomerT, typename OrderT>
    inline void customerOrderReport(HashTable<CustomerT>& customers,
                                    const HashTable<OrderT>& orders) {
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

    inline void adminLogout(bool& isLoggedIn) {
        isLoggedIn = false;
        cout << "Logged out of Admin account. Returning to main menu...\n";
    }

}
#endif

#ifndef ORDERMENU_HPP
#define ORDERMENU_HPP

#include <iostream>
#include <string>
#include "HashTable.hpp"
#include "Order.hpp"
#include "Product.hpp"
using namespace std;

class OrderMenu {
private:
    HashTable<Order> oht;
    int nextOrderNumber = 1;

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

    string generateOrderId() {
        if (nextOrderNumber < 1) {
            nextOrderNumber = 1;
        }
        string candidate;
        do {
            candidate = "O" + to_string(nextOrderNumber++);
        } while (oht.searchTable(candidate) != nullptr);
        return candidate;
    }

public:
    OrderMenu() = default;

    HashTable<Order>& getOrders() { return oht; }
    const HashTable<Order>& getOrders() const { return oht; }

    // Programmatic helper so CustomerMenu / checkout can record an order directly
    string addOrder(const string& custId,
        const OrderItem* items,
        int itemCount) {
        if (custId.empty() || items == nullptr || itemCount <= 0) {
            return "";
        }
        for (int i = 0; i < itemCount; ++i) {
            if (items[i].productId.empty() || items[i].quantity <= 0 ||
                items[i].unitPrice < 0.0) {
                return "";
            }
        }

        string orderId = generateOrderId();
        Order newOrder(orderId, custId, items, itemCount);
        if (oht.insertItem(newOrder)) {
            return orderId;
        }
        return "";
    }

    string addOrder(const string& custId,
        const string& productId,
        const string& productName,
        int amt,
        double price) {
        OrderItem item = { productId, productName, amt, price };
        return addOrder(custId, &item, 1);
    }

    bool removeOrder(const string& orderId) {
        return oht.removeItem(orderId);
    }

    // Cancels an order and puts every item in it back into stock
    void cancelOrderInteractive(HashTable<Product>& products) {
        cout << "\n--- Cancel / Remove Order ---\n";
        if (oht.isEmpty()) {
            cout << "No ongoing orders.\n";
            return;
        }
        string orderId = readNonEmptyLine("Enter Order ID to cancel: ");
        Order* order = oht.searchTable(orderId);
        if (order == nullptr) {
            cout << "Order '" << orderId << "' not found.\n";
            return;
        }

        const OrderItem* items = order->getItems();
        for (int i = 0; i < order->getItemCount(); ++i) {
            Product* product = products.searchTable(items[i].productId);
            if (product != nullptr) {
                product->setProductStock(product->getStock() + items[i].quantity);
                cout << "Restocked " << items[i].quantity << " x " << items[i].productId
                     << " (new stock: " << product->getStock() << ")\n";
            }
            else {
                cout << "Product " << items[i].productId
                     << " no longer exists, so it was not restocked.\n";
            }
        }

        oht.removeItem(orderId);
        cout << "Order '" << orderId << "' cancelled.\n";
    }

    Order* searchOrder(const string& orderId) {
        return oht.searchTable(orderId);
    }

    void searchOrderInteractive() {
        cout << "\n--- Search Order ---\n";
        if (oht.isEmpty()) {
            cout << "No ongoing orders.\n";
            return;
        }
        string orderId = readNonEmptyLine("Enter Order ID: ");
        Order* found = oht.searchTable(orderId);
        if (found != nullptr) {
            found->display();
        }
        else {
            cout << "Order '" << orderId << "' not found.\n";
        }
    }

    void displayAllOrders() const {
        cout << "\n--- Ongoing Orders ---\n";
        if (oht.isEmpty()) {
            cout << "No ongoing orders.\n";
            return;
        }
        oht.printTable();
    }

    void displayReceipt(const string& custId) const {
        cout << "\n--- Customer Receipt (" << custId << ") ---\n";
        if (oht.orderAmt(custId) == 0) {
            cout << "No orders found.\n";
            return;
        }
        double total = 0.0;
        oht.printReceipt(custId, total);
        cout << "Total Amount: " << total << " EGP\n";
    }

    int getCustomerOrderCount(const string& custId) const {
        return oht.orderAmt(custId);
    }

    // Admin-side order management (customers use displayReceipt via CustomerMenu::viewMyOrders)
    void runAdminMenu(HashTable<Product>& products) {
        bool running = true;
        while (running) {
            cout << "\n==============================\n";
            cout << "       ORDER MANAGEMENT\n";
            cout << "==============================\n";
            cout << "1. Search order by ID\n";
            cout << "2. Display all ongoing orders\n";
            cout << "3. Cancel / remove order\n";
            cout << "4. Back\n";
            cout << "==============================\n";

            int choice = readValidInt("Enter your choice (1-4): ", 1);

            switch (choice) {
            case 1:
                searchOrderInteractive();
                break;
            case 2:
                displayAllOrders();
                break;
            case 3:
                cancelOrderInteractive(products);
                break;
            case 4:
                running = false;
                break;
            default:
                cout << "Invalid choice. Please select between 1 and 4.\n";
                break;
            }
        }
    }
};

#endif
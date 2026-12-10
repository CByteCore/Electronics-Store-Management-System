#ifndef ORDERMENU_HPP
#define ORDERMENU_HPP

#include <iostream>
#include <string>
#include "HashTable.hpp"
#include "Order.hpp"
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
        OrderItem item = {productId, productName, amt, price};
        return addOrder(custId, &item, 1);
    }

    void placeOrderInteractive() {
        cout << "\n--- Place New Order ---\n";
        string custId = readNonEmptyLine("Enter Customer ID: ");
        OrderItem* items = nullptr;
        int itemCount = 0;
        char addAnother = 'y';
        while (addAnother == 'y' || addAnother == 'Y') {
            OrderItem* expandedItems = new OrderItem[itemCount + 1];
            for (int i = 0; i < itemCount; ++i) {
                expandedItems[i] = items[i];
            }
            delete[] items;
            items = expandedItems;

            OrderItem& item = items[itemCount++];
            item.productId = readNonEmptyLine("Enter Product ID: ");
            item.productName = readNonEmptyLine("Enter Product Name: ");
            item.quantity = readValidInt("Enter Quantity: ", 1);
            item.unitPrice = readValidDouble("Enter Unit Price (EGP): ", 0.0);

            cout << "Add another product? (y/n): ";
            cin >> addAnother;
            clearInputStream();
        }

        string orderId = addOrder(custId, items, itemCount);
        delete[] items;
        if (!orderId.empty()) {
            cout << "Order placed successfully! Assigned Order ID: " << orderId << "\n";
        } else {
            cout << "Failed to place order.\n";
        }
    }

    bool removeOrder(const string& orderId) {
        return oht.removeItem(orderId);
    }

    void cancelOrderInteractive() {
        cout << "\n--- Cancel / Remove Order ---\n";
        if (oht.isEmpty()) {
            cout << "No ongoing orders.\n";
            return;
        }
        string orderId = readNonEmptyLine("Enter Order ID to remove: ");
        if (oht.removeItem(orderId)) {
            cout << "Order '" << orderId << "' removed successfully.\n";
        } else {
            cout << "Order '" << orderId << "' not found.\n";
        }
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
        } else {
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
        if (oht.isEmpty()) {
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

    void runMenu() {
        bool running = true;
        while (running) {
            cout << "\n==============================\n";
            cout << "          ORDER MENU\n";
            cout << "==============================\n";
            cout << "1. Place New Order\n";
            cout << "2. Search Order by ID\n";
            cout << "3. Cancel / Remove Order\n";
            cout << "4. Display All Ongoing Orders\n";
            cout << "5. Display Customer Receipt\n";
            cout << "6. Customer Order Count\n";
            cout << "7. Back to Main Menu\n";
            cout << "==============================\n";

            int choice = readValidInt("Enter your choice (1-7): ", 1);

            switch (choice) {
                case 1:
                    placeOrderInteractive();
                    break;
                case 2:
                    searchOrderInteractive();
                    break;
                case 3:
                    cancelOrderInteractive();
                    break;
                case 4:
                    displayAllOrders();
                    break;
                case 5: {
                    string custId = readNonEmptyLine("Enter Customer ID: ");
                    displayReceipt(custId);
                    break;
                }
                case 6: {
                    string custId = readNonEmptyLine("Enter Customer ID: ");
                    int count = getCustomerOrderCount(custId);
                    cout << "Customer '" << custId << "' has " << count
                         << (count == 1 ? " order.\n" : " orders.\n");
                    break;
                }
                case 7:
                    running = false;
                    cout << "Returning to main menu...\n";
                    break;
                default:
                    cout << "Invalid choice. Please select between 1 and 7.\n";
                    break;
            }
        }
    }
};

#endif

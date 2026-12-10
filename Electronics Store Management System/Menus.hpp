#ifndef MENUS_HPP
#define MENUS_HPP

#include <iostream>
#include <string>
#include "HashTable.hpp"
#include "Product.hpp"
#include "Order.hpp"
#include "Admin.hpp"
using namespace std;

namespace menu {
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
}

//Order Menu
class OrderMenu {
private:
    HashTable<Order> oht;
    int nextOrderNumber = 1;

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

    string addOrder(const string& custId,
                    const string& productId,
                    const string& productName,
                    int amt,
                    double price) {
        if (custId.empty() || productId.empty() || amt <= 0 || price < 0.0) {
            return "";
        }
        string orderId = generateOrderId();
        Order newOrder(orderId, custId, productId, productName, amt, price);
        if (oht.insertItem(newOrder)) {
            return orderId;
        }
        return "";
    }

    void placeOrderInteractive() {
        cout << "\n--- Place New Order ---\n";
        string custId = menu_io::readNonEmptyLine("Enter Customer ID: ");
        string productId = menu_io::readNonEmptyLine("Enter Product ID: ");
        string productName = menu_io::readNonEmptyLine("Enter Product Name: ");
        int amt = menu_io::readValidInt("Enter Quantity: ", 1);
        double price = menu_io::readValidDouble("Enter Unit Price (EGP): ", 0.0);

        string orderId = addOrder(custId, productId, productName, amt, price);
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
        string orderId = menu_io::readNonEmptyLine("Enter Order ID to remove: ");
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
        string orderId = menu_io::readNonEmptyLine("Enter Order ID: ");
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

    void run() {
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
            cout << "0. Back to Main Menu\n";
            cout << "==============================\n";

            int choice = menu_io::readValidInt("Enter your choice (0-6): ", 0);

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
                    string custId = menu_io::readNonEmptyLine("Enter Customer ID: ");
                    displayReceipt(custId);
                    break;
                }
                case 6: {
                    string custId = menu_io::readNonEmptyLine("Enter Customer ID: ");
                    int count = getCustomerOrderCount(custId);
                    cout << "Customer '" << custId << "' has " << count
                         << (count == 1 ? " order.\n" : " orders.\n");
                    break;
                }
                case 0:
                    running = false;
                    cout << "Returning to main menu...\n";
                    break;
                default:
                    cout << "Invalid choice. Please select between 0 and 6.\n";
                    break;
            }
        }
    }
};

//Admin Menu
template <typename CustomerT>
class AdminMenu {
private:
    Admin& admin;
    HashTable<Product>& products;
    HashTable<CustomerT>& customers;
    const HashTable<Order>& orders;

public:
    AdminMenu(Admin& adminRef,
              HashTable<Product>& productsRef,
              HashTable<CustomerT>& customersRef,
              const HashTable<Order>& ordersRef)
        : admin(adminRef),
          products(productsRef),
          customers(customersRef),
          orders(ordersRef) {}

    void run() {
        if (!admin.isLoggedIn()) {
            if (!admin.signIn()) {
                cout << "Too many failed login attempts. Returning to main menu...\n";
                return;
            }
        }

        while (admin.isLoggedIn()) {
            cout << "\n==============================\n";
            cout << "          ADMIN MENU\n";
            cout << "==============================\n";
            cout << "1. Display Products\n";
            cout << "2. Adjust Product\n";
            cout << "3. Delete Product\n";
            cout << "4. Add New Product\n";
            cout << "5. Low-Stock Report\n";
            cout << "6. Customer Order Report\n";
            cout << "0. Log Out\n";
            cout << "==============================\n";

            int choice = menu_io::readValidInt("Enter your choice (0-6): ", 0);

            switch (choice) {
                case 1:
                    admin.displayProducts(products);
                    break;
                case 2:
                    admin.adjustProduct(products);
                    break;
                case 3:
                    admin.deleteProduct(products);
                    break;
                case 4:
                    admin.addProduct(products);
                    break;
                case 5:
                    admin.lowStockReport(products);
                    break;
                case 6:
                    admin.customerOrderReport(customers, orders);
                    break;
                case 0:
                    admin.logout();
                    break;
                default:
                    cout << "Invalid choice. Please select between 0 and 6.\n";
                    break;
            }
        }
    }
};

//MainMenu
template <typename CustomerT>
class MainMenu {
private:
    HashTable<Product> products;
    HashTable<CustomerT> customers;
    OrderMenu orderMenu;
    Admin admin;
    AdminMenu<CustomerT> adminMenu;

public:
    MainMenu()
        : adminMenu(admin, products, customers, orderMenu.getOrders()) {
        Admin::loadInitialProducts(products);
    }

    HashTable<Product>& getProducts() { return products; }
    HashTable<CustomerT>& getCustomers() { return customers; }
    OrderMenu& getOrderMenu() { return orderMenu; }
    Admin& getAdmin() { return admin; }

    void run() {
        bool running = true;
        while (running) {
            cout << "\n========================================\n";
            cout << "   ELECTRONICS STORE MANAGEMENT SYSTEM\n";
            cout << "========================================\n";
            cout << "1. Admin Menu\n";
            cout << "2. Order Menu\n";
            cout << "0. Exit\n";
            cout << "========================================\n";

            int choice = menu_io::readValidInt("Enter your choice (0-2): ", 0);

            switch (choice) {
                case 1:
                    adminMenu.run();
                    break;
                case 2:
                    orderMenu.run();
                    break;
                case 0:
                    running = false;
                    cout << "Exiting system. Goodbye!\n";
                    break;
                default:
                    cout << "Invalid choice. Please select between 0 and 2.\n";
                    break;
            }
        }
    }
};

#endif

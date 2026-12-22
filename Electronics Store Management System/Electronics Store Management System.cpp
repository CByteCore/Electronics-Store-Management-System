#include <iostream>
#include "HashTable.hpp"
#include "Product.hpp"
#include "Customer.hpp"
#include "Order.hpp"
#include "Admin.hpp"
#include "OrderMenu.hpp"
#include "CustomerMenu.hpp"
#include "AdminMenu.hpp"
#include "FileHandler.hpp"
using namespace std;

//reuse the input helper in adminpt2.hpp 
using admin_pt2::readValidInt;
using admin_pt2::readNonEmptyLine;


//Customer side: register / sign in, then the signed-in menu
static void runCustomerMenu(CustomerMenu& cm) {
    // 1) register or sign in
    while (true) {
        cout << "\n==============================\n";
        cout << "        CUSTOMER ACCESS\n";
        cout << "==============================\n";
        cout << "1. Register\n";
        cout << "2. Sign in\n";
        cout << "3. Back to main menu\n";
        cout << "==============================\n";

        int choice = readValidInt("Enter your choice (1-3): ", 1);
        if (choice == 1) {
            string name = readNonEmptyLine("Enter your name: ");
            string email = readNonEmptyLine("Enter your email: ");
            string password = readNonEmptyLine("Choose a password: ");
            cm.registerCustomer(name, email, password);   // prints the new customer ID
        }
        else if (choice == 2) {
            string id = readNonEmptyLine("Enter your Customer ID: ");
            string password = readNonEmptyLine("Enter your password: ");
            if (cm.signIn(id, password)) break;       // signIn prints the welcome / error message
        }
        else if (choice == 3) {
            return;
        }
        else {
            cout << "Invalid choice. Please select between 1 and 3.\n";
        }
    }

    //signed-in menu
    bool running = true;
    while (running) {
        cout << "\n==============================\n";
        cout << "         CUSTOMER MENU\n";
        cout << "==============================\n";
        cout << "1. Display products\n";
        cout << "2. search products by brand\n";
        cout << "3. Add product to cart\n";
        cout << "4. View cart\n";
        cout << "5. Remove product from cart\n";
        cout << "6. Checkout\n";
        cout << "7. View receipt / my orders\n";
        cout << "8. Return purchased product(from order)\n";
        cout << "9. Log out\n";
        cout << "==============================\n";

        int choice = readValidInt("Enter your choice (1-9): ", 1);
        switch (choice) {
        case 1:
            cm.displayProducts();
            break;
        case 2: {
            string brand = readNonEmptyLine("Enter brand name: ");
            cm.searchBrand(brand);
            break;
        }
        case 3: {
            string pid = readNonEmptyLine("Enter Product ID: ");
            int qty = readValidInt("Enter quantity: ", 1);
            cm.addToCart(pid, qty);
            break;
        }
        case 4:
            cm.displayCart();
            break;
        case 5: {
            string pid = readNonEmptyLine("Enter Product ID to remove: ");
            int qty = readValidInt("Enter quantity to remove: ", 1);
            cm.returnProduct(pid, qty);
            break;
        }
        case 6:
            cm.checkout();
            break;
        case 7:
            cm.viewMyOrders();
            break;
        case 8: {
            string orderId = readNonEmptyLine("Enter Order ID: ");
            string productId = readNonEmptyLine("Enter Product ID to return: ");
            int qty = readValidInt("Enter quantity to return: ", 1);
            cm.returnOrderedProduct(orderId, productId, qty);
            break;
        }
        case 9:
            cm.logOut();              // puts leftover cart items back into stock
            running = false;
            break;
        default:
            cout << "Invalid choice. Please select between 1 and 9.\n";
            break;
        }
    }
}

// Main menu: customer
static void runMainMenu(HashTable<Product>& products, int& nextProductNumber,
    HashTable<Customer>& customers,
    HashTable<Admin>& admins,
    OrderMenu& orderMenu,
    CustomerMenu& customerMenu) {
    bool running = true;
    while (running) {
        cout << "\n==============================\n";
        cout << "           MAIN MENU\n";
        cout << "==============================\n";
        cout << "1. Customer\n";
        cout << "2. Admin\n";
        cout << "3. Exit\n";
        cout << "==============================\n";

        int choice = readValidInt("Enter your choice (1-3): ", 1);
        switch (choice) {
        case 1:
            runCustomerMenu(customerMenu);
            FileHandler::saveAll(products, customers, orderMenu.getOrders(), admins); // autosave
            break;
        case 2: {
            Admin* admin = admins.searchTable("A1");
            if (admin == nullptr) {
                cout << "No admin account found.\n";
                break;
            }
            admin_pt2::runAdminPt2Menu(*admin, products, customers,
                orderMenu, nextProductNumber);
            FileHandler::saveAll(products, customers, orderMenu.getOrders(), admins); // autosave
            break;
        }
        case 3:
            running = false;
            break;
        default:
            cout << "Invalid choice. Please select between 1 and 3.\n";
            break;
        }
    }
}

int main() {
	cout << fixed << setprecision(2); //prices precision for all outputs
    HashTable<Product> products;
    HashTable<Customer> customers;
    HashTable<Admin> admins;
    OrderMenu orderMenu; // owns the HashTable<Order>
    int nextProductNumber = 1001;
    int nextCustomerNumber = 1001;
    int nextOrderNumber = 1;

    FileHandler::loadAll(products, nextProductNumber,
        customers, nextCustomerNumber,
        orderMenu.getOrders(), nextOrderNumber,
        admins);

    CustomerMenu customerMenu(products, customers, orderMenu);

    runMainMenu(products, nextProductNumber, customers, admins, orderMenu, customerMenu);

    FileHandler::saveAll(products, customers, orderMenu.getOrders(), admins);
    cout << "Data saved. Goodbye!\n";
    return 0;
}
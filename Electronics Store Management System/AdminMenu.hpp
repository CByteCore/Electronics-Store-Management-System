#ifndef ADMINMENU_HPP
#define ADMINMENU_HPP

#include <iostream>
#include "Admin.hpp"
#include "adminpt2.hpp"
#include "OrderMenu.hpp"
using namespace std;

namespace admin_pt2 {

    inline void runAdminPt2Menu(Admin& admin,
        HashTable<Product>& products,
        HashTable<Customer>& customers,
        OrderMenu& orderMenu,
        int& nextProductNumber) {
        if (!admin.isLoggedIn() && !admin.signIn()) {
            cout << "Too many failed attempts. Returning to main menu...\n";
            return;
        }

        while (admin.isLoggedIn()) {
            cout << "\n==============================\n";
            cout << "          ADMIN MENU\n";
            cout << "==============================\n";
            cout << "1. Display products\n";
            cout << "2. Adjust product\n";
            cout << "3. Delete product\n";
            cout << "4. Add new product\n";
            cout << "5. Low-stock report\n";
            cout << "6. Customer order report\n";
            cout << "7. Manage orders\n";
			cout << "8. Search products by brand\n";
            cout << "9. Log out\n";
            cout << "==============================\n";

            int choice = readValidInt("Enter your choice (1-9): ", 1);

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
                addProduct(products, nextProductNumber);
                break;
            case 5:
                lowStockReport(products);
                break;
            case 6:
                customerOrderReport(customers, orderMenu.getOrders());
                break;
            case 7:
                orderMenu.runAdminMenu(products);
                break;
            case 8:
                searchByBrand(products);
                break;
            case 9:
                admin.logout();
                break;
            default:
                cout << "Invalid choice. Please select between 1 and 9.\n";
                break;
            }
        }
    }

}

#endif
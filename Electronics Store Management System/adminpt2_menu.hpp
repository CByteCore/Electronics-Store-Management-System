#ifndef ADMINPT2_MENU_HPP
#define ADMINPT2_MENU_HPP

#include <iostream>
#include "adminpt2.hpp"
using namespace std;

namespace admin_pt2 {

    template <typename ProductT, typename CustomerT, typename OrderT>
    inline void runAdminPt2Menu(HashTable<ProductT>& products,
                                HashTable<CustomerT>& customers,
                                const HashTable<OrderT>& orders,
                                int& nextProductNumber,
                                bool& isLoggedIn) {
        while (isLoggedIn) {
            cout << "\n==============================\n";
            cout << "     ADMIN MENU (PART 2)\n";
            cout << "==============================\n";
            cout << "1. Sign in\n";
            cout << "2. Display products\n"
            cout << "3. Adjust product\n"
            cout << "4. Delete product\n"
            cout << "5. Add New Product\n";
            cout << "6. Low-Stock Report\n";
            cout << "7. Customer Order Report\n";
            cout << "8. Log Out\n";
            cout << "==============================\n";

            int choice = readValidInt("Enter your choice (1-4): ", 1);

            switch (choice) {
                case 1:
                    adminLogin();
                    break;
                case 2:
                    displayProducts(products);
                    break;
                case 3:
                    adjustProduct();
                    break;
                case 4:
                    deleteProduct();
                    break;
                case 5:
                    addProduct(products, nextProductNumber);
                    break;
                case 6:
                    lowStockReport(products);
                    break;
                case 7:
                    customerOrderReport(customers, orders);
                    break;
                case 8:
                    adminLogout(isLoggedIn);
                    break;
                default:
                    cout << "Invalid choice. Please select between 1 and 4.\n";
                    break;
            }
        }
    }

}

#endif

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

int main()
{
    HashTable<Product> products;
    HashTable<Customer> customers;
    HashTable<Admin> admins;
    OrderMenu orderMenu; //contains HashTable<Order>
    int nextProductNumber = 1001;
    int nextCustomerNumber = 1;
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


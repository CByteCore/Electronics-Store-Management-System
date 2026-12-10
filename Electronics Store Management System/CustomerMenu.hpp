#include <string>
#include <iostream>
#include <iomanip>
using namespace std;

#include "Customer.hpp"
#include "Product.hpp"

class CustomerMenu {
    private:
    HashTable<Customer> cht;
    HashTable<Product>* pht;
    Customer* signedInCustomer;

    
    public:
    CustomerMenu(HashTable<Product>& productHashTable) : pht(productHashTable) {}

    void registerCustomer(string name, string email){
        ht.insertItem(*new Customer(name, email));
    }

    void signIn(Customer& customer) {
        if (ht.searchTable(customer.getId()))
            signedInCustomer = customer;
    }

    void displayProducts() {
        pht->printTable();
    };

    void addToCart(string productId, int quantity) {
        Product &p = searchTable(productId);

        if (!p) {
            cout << "Product not found" << endl;
            return;
        }
        
        p.quantity -= quantity; // Update product stock
        signedInCustomer->cart.addNode(p);
    }

    void displayCart() {
        for (Product p in (signedInCustomer->cart.getProducts())) {
            cout << "_________________________________________________";
            cout << "|" << setw(50) << "|\n|" << setw(45) << p.getName() << setw(5) << p.getPrice() << "|\n|" << setw(50) << "|\n|" << setw(50) << "|\n";
        }
        cout << "_________________________________________________";
    }

    void checkout() {
        // m3rf4
        signedInCustomer->cart.clear();
    }
};
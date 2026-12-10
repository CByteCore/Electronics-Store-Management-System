#include <string>
#include <iostream>
#include <iomanip>
using namespace std;

#include "HashTable.hpp"
#include "Customer.hpp"
#include "Product.hpp"

class CustomerMenu {
    private:
    HashTable<Customer> cht;
    HashTable<Product>& pht;
    Customer* signedInCustomer;

    
    public:
    CustomerMenu(HashTable<Product>& productHashTable) : pht(productHashTable) {}

    void registerCustomer(string name, string email){
        cht.insertItem(*new Customer(name, email));
    }

    void signIn(Customer& customer) {
        if (cht.searchTable(customer.getId()))
            signedInCustomer = &customer;
    }

    void displayProducts() {
        pht.printTable();
    };

    void addToCart(string productId, int quantity) {
        Product p = *pht.searchTable(productId);

        if (!&p) {
            cout << "Product not found" << endl;
            return;
        }
        
        p.setProductStock(p.getStock() - quantity); // Update product stock
        signedInCustomer->addProduct(p);
    }

    void displayCart() {
        Product *p = signedInCustomer->getProducts();
        for (int i = 0; i < signedInCustomer->getCartItemCount(); i++) {
            cout << "_________________________________________________";
            cout << "|" << setw(50) << "|\n|" << setw(45) << p[i].getProductName() << setw(5) << p[i].getProductPrice() << "|\n|" << setw(50) << "|\n|" << setw(50) << "|\n";
        }
        cout << "_________________________________________________";
    }

    void checkout() {
        // m3rf4
        signedInCustomer->clearCart();
    }

    void displayReciept() {
        //me7tag orders
    }
};
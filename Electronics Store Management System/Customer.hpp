#ifndef CUSTOMER_HPP
#define CUSTOMER_HPP

#include <string>
using namespace std;

#include "Cart.hpp"
#include "Product.hpp"

class Customer {
private:
    inline static int nextId = 1;
    string id;
    string name;
    string email;
    Cart cart;

public:
    Customer(string& name, string& email)
        : id("C" + to_string(nextId++)), name(name), email(email) {}

    Customer(const string& id, const string& name, const string& email)
        : id(id), name(name), email(email) {}

    const string& getUserName() const {return name;}
    const string& getEmail() const {return email;}

    bool addProduct(Product& product, int quantity) {
        return cart.addProduct(product, quantity);
    }

    int removeProduct(const string& productId, int quantity) {
        return cart.removeProduct(productId, quantity);
    }

    OrderItem* getCartItems() {
        return cart.getItems();
    }

    int getCartItemCount() {
        return cart.size();
    }

    void clearCart() {
        cart.clear();
    }

    string getId() const {
        return id;
    }

    static void setNextId(int n) {
        nextId = n; 
    }
};

#endif

#ifndef CUSTOMER_HPP
#define CUSTOMER_HPP

#include <string>
using namespace std;

#include "Cart.hpp"
#include "Product.hpp"

class Customer {
private:
    inline static int nextId = 1001;
    string id;
    string name;
    string email;
    string password;
    Cart cart;

public:
    // Registration: assigns the next ID automatically (C1001, C1002, ...)
    Customer(const string& name, const string& email, const string& password)
        : id("C" + to_string(nextId++)), name(name), email(email), password(password) {}

    // Restore from file: keeps the saved ID
    Customer(const string& id, const string& name, const string& email, const string& password)
        : id(id), name(name), email(email), password(password) {}

    const string& getUserName() const { return name; }
    const string& getEmail() const { return email; }
    const string& getPassword() const { return password; }
    bool checkPassword(const string& attempt) const { return attempt == password; }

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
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
    Customer(const string& name, const string& email)
        : id(to_string(nextId++)), name(name), email(email) {}

    int removeProduct(const string& productId, int quantity) {
        return cart.removeNode(productId, quantity);
    }

    bool addProduct(const Product& product, int quantity) {
        return cart.addNode(product, quantity);
    }

    const OrderItem* getCartItems() const {
        return cart.getItems();
    }

    int getCartItemCount() const {
        return cart.size();
    }

    void clearCart() {
        cart.clear();
    }

    string getId() const {
        return id;
    }
};

#endif

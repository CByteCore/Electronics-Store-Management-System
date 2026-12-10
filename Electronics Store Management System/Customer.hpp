#include <string>
using namespace std;

#include "Cart.hpp"
#include "Product.hpp"

class Customer {
    private:
    inline static string baseId = "1";
    string id, name, email;
    Cart cart;

    public:
    Customer(string name, string email) : name(name), email(email) {
        id = baseId;
        int baseIdInt = 0;
        for (int i = 0; i < baseId.length(); i++) {
            baseIdInt += (10 ^ i) * baseId[baseId.length() - i - 1];
        }
        baseId = baseIdInt;
    }

    void addProduct(Product p) {
        cart.addNode(p);
    }

    Product* getProducts() {
        return cart.getProducts();
    }

    int getCartItemCount() {
        return cart.size();
    }

    void clearCart() {
        cart.clear();
    }

    string getId() {return id;}
};
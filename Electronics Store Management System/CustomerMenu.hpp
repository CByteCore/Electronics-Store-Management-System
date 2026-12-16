#ifndef CUSTOMERMENU_HPP
#define CUSTOMERMENU_HPP

#include <iostream>
#include "HashTable.hpp"
#include "Customer.hpp"
#include "Product.hpp"
#include "OrderMenu.hpp"

class CustomerMenu {
private:
    HashTable<Customer>& cht;
    HashTable<Product>& pht;
    OrderMenu& om;
    Customer* signedInCustomer;

public:
    CustomerMenu(HashTable<Product>& productHashTable,
                 HashTable<Customer>& customerHashTable,
                 OrderMenu& orderMenu)
        : cht(customerHashTable),
          pht(productHashTable),
          om(orderMenu),
          signedInCustomer(nullptr) {}

    void registerCustomer(const string& name, const string& email) {
        cht.insertItem(Customer(name, email));
    }

    bool signIn(const Customer& customer) {
        signedInCustomer = cht.searchTable(customer.getId());
        return signedInCustomer != nullptr;
    }

    void displayProducts() {
        pht.printTable();
    }

    void addToCart(const string& productId, int quantity) {
        if (signedInCustomer == nullptr) {
            cout << "Please sign in first.\n";
            return;
        }
        if (quantity <= 0) {
            cout << "Quantity must be greater than zero.\n";
            return;
        }

        Product* product = pht.searchTable(productId);
        if (product == nullptr) {
            cout << "Product not found.\n";
            return;
        }
        if (product->getStock() < quantity) {
            cout << "Insufficient stock.\n";
            return;
        }
        if (!signedInCustomer->addProduct(*product, quantity)) {
            cout << "Could not add product to cart.\n";
            return;
        }

        product->setProductStock(product->getStock() - quantity);
    }

    void displayCart() const {
        if (signedInCustomer == nullptr) {
            cout << "Please sign in first.\n";
            return;
        }

        const OrderItem* items = signedInCustomer->getCartItems();
        double total = 0.0;
        for (int i = 0; i < signedInCustomer->getCartItemCount(); ++i) {
            cout << items[i].productName << " (" << items[i].productId << ")"
                << " | Qty: " << items[i].quantity
                << " | Price: " << items[i].unitPrice << " EGP"
                << " | Subtotal: " << items[i].getTotal() << " EGP\n";
            total += items[i].getTotal();
        }
        cout << "Cart Total: " << total << " EGP\n";
    }

    void checkout() {
        if (signedInCustomer == nullptr) {
            cout << "Please sign in first.\n";
            return;
        }
        if (signedInCustomer->getCartItemCount() == 0) {
            cout << "Your cart is empty.\n";
            return;
        }

        const OrderItem *products = signedInCustomer->getCartItems();
        for (int i = 0; i < signedInCustomer->getCartItemCount(); i++) {
            const OrderItem cartItem = products[i];
            Product *product = pht.searchTable(cartItem.productId);
            
            if (cartItem.quantity > product->getStock()) {
            cout << "Insufficient stock.\n";
            return;
        }}
        
        string orderId = om.addOrder(
            signedInCustomer->getId(),
            signedInCustomer->getCartItems(),
            signedInCustomer->getCartItemCount());
        if (orderId.empty()) {
            cout << "Could not place order; your cart has been kept.\n";
            return;
        }

        displayCart();
        cout << "Order placed successfully! Assigned Order ID: " << orderId << "\n";
        signedInCustomer->clearCart();
    }

    void returnProduct(const string& productId, int quantity) {
        if (signedInCustomer == nullptr || quantity <= 0) {
            cout << "Please sign in and enter a valid quantity.\n";
            return;
        }

        int returnedQuantity = signedInCustomer->removeProduct(productId, quantity);
        if (returnedQuantity == 0) {
            cout << "Product not found in cart.\n";
            return;
        }

        Product* product = pht.searchTable(productId);
        if (product != nullptr) {
            product->setProductStock(product->getStock() + returnedQuantity);
        }
    }

    void logOut() {
        signedInCustomer = nullptr;
    }
};

#endif

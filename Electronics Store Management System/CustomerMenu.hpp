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
    CustomerMenu(HashTable<Product>& productHashTable, HashTable<Customer>& customerHashTable, OrderMenu& orderMenu)
        : cht(customerHashTable), pht(productHashTable), om(orderMenu), signedInCustomer(nullptr) {}

    void registerCustomer(string& name, string& email) {
        // TODO: Check if user exists
        cht.insertItem(Customer(name, email));
    }

    bool signIn(const string& customerId) {
        signedInCustomer = cht.searchTable(customerId);
        return signedInCustomer != nullptr;
    }

    bool signIn(const Customer& customer) {
        return signIn(customer.getId());
    }

    void displayProducts() {
        pht.printInStock();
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

    void displayCart() {
        if (signedInCustomer == nullptr) {
            cout << "Please sign in first.\n";
            return;
        }

        int count = signedInCustomer->getCartItemCount();
        if (count == 0) {
            cout << "Your cart is empty.\n";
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
        delete[] items;
    }

    void checkout() {
        if (signedInCustomer == nullptr) {
            cout << "Please sign in first.\n";
            return;
        }
        int count = signedInCustomer->getCartItemCount();
        if (count == 0) {
            cout << "Your cart is empty.\n";
            return;
        }

        OrderItem* items = signedInCustomer->getCartItems();
        string orderId = om.addOrder(signedInCustomer->getId(), items, count);
        delete[] items;

        if (orderId.empty()) {
            cout << "Could not place order; your cart has been kept.\n";
            return;
        }

        displayCart();
        cout << "Order placed successfully! Assigned Order ID: " << orderId << "\n";
        signedInCustomer->clearCart();
    }

    void returnProduct(string& productId, int quantity) {
        if (signedInCustomer == nullptr) {
            cout << "Please sign in first.\n";
            return;
        }


        int returnedQuantity = signedInCustomer->removeProduct(productId, quantity);
        if (returnedQuantity == 0) {
            return;
        }

        Product* product = pht.searchTable(productId);
        if (product != nullptr) {
            product->setProductStock(product->getStock() + returnedQuantity);
        }
    }

    // The signed-in customer's own past orders
    void viewMyOrders() {
        if (signedInCustomer == nullptr) {
            cout << "Please sign in first.\n";
            return;
        }
        om.displayReceipt(signedInCustomer->getId());
    }

	void searchBrand(const string& brand) {
        cout << "\n--- Products by Brand (" << brand << ") ---\n";
        if (pht.isEmpty()) {
            cout << "No products available.\n";
            return;
        }
		pht.printByBrand(brand);
	}

    // Anything still in the cart goes back to stock (otherwise that stock would be lost on save)
    void logOut() {
        if (signedInCustomer != nullptr) {
            int count = signedInCustomer->getCartItemCount();
            if (count > 0) {
                OrderItem* items = signedInCustomer->getCartItems();
                for (int i = 0; i < count; ++i) {
                    Product* product = pht.searchTable(items[i].productId);
                    if (product != nullptr) {
                        product->setProductStock(product->getStock() + items[i].quantity);
                    }
                }
                delete[] items;
                signedInCustomer->clearCart();
            }
        }
        signedInCustomer = nullptr;
    }
};

#endif

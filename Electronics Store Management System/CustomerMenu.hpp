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

    void registerCustomer(const string& name, const string& email, const string& password) {
        if (name.empty() || email.empty() || password.empty()) {
            cout << "Name, email and password cannot be empty.\n";
            return;
        }
        if (email.find('@') == string::npos) {
            cout << "Please enter a valid email address.\n";
            return;
        }
        if (cht.userExists(name, email)) {
            cout << "A customer with this name or email already exists.\n";
            return;
        }
        Customer customer(name, email, password);
        string id = customer.getId();
        if (cht.insertItem(customer)) {
            cout << "Registered successfully! Your Customer ID is: " << id << "\n";
        }
        else {
            cout << "Registration failed.\n";
        }
    }

    bool signIn(const string& customerId, const string& password) {
        Customer* customer = cht.searchTable(customerId);
        if (customer == nullptr || !customer->checkPassword(password)) {
            cout << "Invalid customer ID or password.\n";
            return false;
        }
        signedInCustomer = customer;
        cout << "Welcome, " << customer->getUserName() << "!\n";
        return true;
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

    void returnProduct(const string& productId, int quantity) {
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
        if (pht.isEmpty()) {
            cout << "No products available.\n";
            return;
        }
        cout << "\n--- Products by Brand (" << brand << ") ---\n";
        if (!pht.printByBrand(brand)) {
            cout << "No products found for brand \"" << brand << "\".\n";
        }
    }

    void returnOrderedProduct(const string& orderId, const string& productId, int qty) {
        if (!signedInCustomer) { cout << "Please sign in first.\n"; return; }
        Order* order = om.searchOrder(orderId);
        if (!order || order->getcustId() != signedInCustomer->getId()) {
            cout << "Order not found.\n"; return;
        }

        int count = order->getItemCount(), idx = -1;
        const OrderItem* items = order->getItems();
        for (int i = 0; i < count; ++i) if (items[i].productId == productId) { idx = i; break; }
        if (idx < 0 || qty <= 0 || qty > items[idx].quantity) {
            cout << "Invalid product or return quantity.\n"; return;
        }

        if (auto* p = pht.searchTable(productId)) {
            p->setProductStock(p->getStock() + qty);
            cout << "Returned " << qty << " unit(s) of " << productId
                << ". New stock: " << p->getStock() << "\n";
        }
        else {
            cout << "Returned " << qty << " unit(s) of " << productId
                << " (product no longer in the catalogue, stock not updated).\n";
        }
        if (qty == items[idx].quantity && count == 1) { om.removeOrder(orderId); return; }

        int keep = (qty < items[idx].quantity) ? count : count - 1;
        OrderItem* buf = new OrderItem[keep];
        for (int i = 0, w = 0; i < count; ++i) {
            if (i == idx && qty == items[i].quantity) continue;
            buf[w] = items[i];
            if (i == idx) buf[w].quantity -= qty;
            ++w;
        }
        *order = Order(order->getId(), order->getcustId(), buf, keep);
        delete[] buf;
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
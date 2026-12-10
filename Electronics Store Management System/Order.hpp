#ifndef ORDER_HPP
#define ORDER_HPP

#include <iostream>
#include <string>
using namespace std;

class Order {
private:
    string orderId;
    string custId;
    string productId;
    string productName;
    int amt;
    double price;

public:
    Order() : amt(0), price(0.0) {}

    Order(const string& orderId,
          const string& custId,
          const string& productId,
          const string& productName,
          int amt,
          double price)
        : orderId(orderId),
          custId(custId),
          productId(productId),
          productName(productName),
          amt(amt),
          price(price) {}

    // Getters required by HashTable<Order>
    string getId() const { return orderId; }
    string getcustId() const { return custId; }
    int getAmt() const { return amt; }
    double getPrice() const { return price; }

    // Additional getters
    string getProductId() const { return productId; }
    string getProductName() const { return productName; }
    double getTotal() const { return amt * price; }

    // Setters
    void setOrderId(const string& id) { orderId = id; }
    void setCustId(const string& id) { custId = id; }
    void setProductId(const string& id) { productId = id; }
    void setProductName(const string& name) { productName = name; }
    void setAmt(int amount) { amt = amount; }
    void setPrice(double unitPrice) { price = unitPrice; }

    void display() const {
        cout << orderId
             << " | Customer: " << custId
             << " | Product: " << productName << " (" << productId << ")"
             << " | Qty: " << amt
             << " | Price: " << price << " EGP"
             << " | Subtotal: " << (amt * price) << " EGP\n";
    }
};

using Orders = Order;

#endif

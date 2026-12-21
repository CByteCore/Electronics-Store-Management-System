#ifndef ORDER_HPP
#define ORDER_HPP

#include <iostream>
#include <string>
using namespace std;

class OrderItem {
public:
    string productId;
    string productName;
    int quantity = 0;
    double unitPrice = 0;

    double getTotal() const {
        return quantity * unitPrice;
    }

    OrderItem() {};

    OrderItem(const string& id, const string& name, int qty, double price)
        : productId(id), productName(name), quantity(qty), unitPrice(price) {}

    OrderItem(OrderItem& other) : productId(other.productId), productName(other.productName), quantity(other.quantity), unitPrice(other.unitPrice) {};
};

class Order {
private:
    string orderId;
    string custId;
    OrderItem* items;
    int itemCount;

    void copyItems(const OrderItem* source, int count) {
        itemCount = count;
        items = count > 0 ? new OrderItem[count] : nullptr;
        for (int i = 0; i < count; ++i) {
            items[i] = source[i];
        }
    }

public:
    Order() : items(nullptr), itemCount(0) {}

    Order(const string& orderId,
          const string& custId,
          const OrderItem* items,
          int itemCount)
        : orderId(orderId), custId(custId), items(nullptr), itemCount(0) {
        copyItems(items, itemCount);
    }

    Order(const string& orderId,
          const string& custId,
          const string& productId,
          const string& productName,
          int amt,
          double price)
        : orderId(orderId), custId(custId), items(new OrderItem[1]), itemCount(1) {
        items[0] = {productId, productName, amt, price};
    }

    Order(const Order& other)
        : orderId(other.orderId), custId(other.custId), items(nullptr), itemCount(0) {
        copyItems(other.items, other.itemCount);
    }

    Order& operator=(const Order& other) {
        if (this != &other) {
            OrderItem* copiedItems = other.itemCount > 0
                ? new OrderItem[other.itemCount]
                : nullptr;
            for (int i = 0; i < other.itemCount; ++i) {
                copiedItems[i] = other.items[i];
            }

            delete[] items;
            orderId = other.orderId;
            custId = other.custId;
            items = copiedItems;
            itemCount = other.itemCount;
        }
        return *this;
    }

    ~Order() {
        delete[] items;
    }

    string getId() const { return orderId; }
    string getcustId() const { return custId; }
    const OrderItem* getItems() const { return items; }
    int getItemCount() const { return itemCount; }

    int getAmt() const {
        int quantity = 0;
        for (int i = 0; i < itemCount; ++i) {
            quantity += items[i].quantity;
        }
        return quantity;
    }

    double getPrice() const {
        return itemCount == 0 ? 0.0 : items[0].unitPrice;
    }

    string getProductId() const {
        return itemCount == 0 ? "" : items[0].productId;
    }

    string getProductName() const {
        return itemCount == 0 ? "" : items[0].productName;
    }

    double getTotal() const {
        double total = 0.0;
        for (int i = 0; i < itemCount; ++i) {
            total += items[i].getTotal();
        }
        return total;
    }

    void setOrderId(const string& id) { orderId = id; }
    void setCustId(const string& id) { custId = id; }
    void setProductId(const string& id) {
        if (itemCount > 0) items[0].productId = id;
    }
    void setProductName(const string& name) {
        if (itemCount > 0) items[0].productName = name;
    }
    void setAmt(int amount) {
        if (itemCount > 0) items[0].quantity = amount;
    }
    void setPrice(double unitPrice) {
        if (itemCount > 0) items[0].unitPrice = unitPrice;
    }

    void display() const {
        cout << orderId << " | Customer: " << custId << '\n';
        for (int i = 0; i < itemCount; ++i) {
            cout << "  Product: " << items[i].productName << " (" << items[i].productId << ")"
                 << " | Qty: " << items[i].quantity
                 << " | Price: " << items[i].unitPrice << " EGP"
                 << " | Subtotal: " << items[i].getTotal() << " EGP\n";
        }
        cout << "  Order Total: " << getTotal() << " EGP\n";
    }
};

using Orders = Order;

#endif

#ifndef CART_HPP
#define CART_HPP

#include "Order.hpp"
#include "Product.hpp"

class Cart {
private:
    OrderItem* items;
    int itemCount;

public:
    Cart() : items(nullptr), itemCount(0) {}

    Cart(const Cart& other) : items(nullptr), itemCount(0) {
        if (other.itemCount > 0) {
            items = new OrderItem[other.itemCount];
            for (int i = 0; i < other.itemCount; ++i) {
                items[i] = other.items[i];
            }
            itemCount = other.itemCount;
        }
    }

    Cart& operator=(const Cart& other) {
        if (this != &other) {
            OrderItem* copiedItems = other.itemCount > 0
                ? new OrderItem[other.itemCount]
                : nullptr;
            for (int i = 0; i < other.itemCount; ++i) {
                copiedItems[i] = other.items[i];
            }

            delete[] items;
            items = copiedItems;
            itemCount = other.itemCount;
        }
        return *this;
    }

    ~Cart() {
        delete[] items;
    }

    bool addNode(const Product& product, int quantity) {
        if (product.getId().empty() || quantity <= 0) {
            return false;
        }

        for (int i = 0; i < itemCount; ++i) {
            if (items[i].productId == product.getId()) {
                items[i].quantity += quantity;
                return true;
            }
        }

        OrderItem* expandedItems = new OrderItem[itemCount + 1];
        for (int i = 0; i < itemCount; ++i) {
            expandedItems[i] = items[i];
        }
        expandedItems[itemCount] = {
            product.getId(),
            product.getProductName(),
            quantity,
            product.getProductPrice()
        };
        delete[] items;
        items = expandedItems;
        ++itemCount;
        return true;
    }

    int removeNode(const string& productId, int quantity) {
        if (quantity <= 0) {
            return 0;
        }

        for (int i = 0; i < itemCount; ++i) {
            if (items[i].productId != productId) {
                continue;
            }

            int removed = quantity < items[i].quantity ? quantity : items[i].quantity;
            items[i].quantity -= removed;
            if (items[i].quantity == 0) {
                for (int j = i; j < itemCount - 1; ++j) {
                    items[j] = items[j + 1];
                }
                --itemCount;
                if (itemCount == 0) {
                    delete[] items;
                    items = nullptr;
                }
            }
            return removed;
        }
        return 0;
    }

    const OrderItem* getItems() const {
        return items;
    }

    int size() const {
        return itemCount;
    }

    void clear() {
        delete[] items;
        items = nullptr;
        itemCount = 0;
    }
};

#endif

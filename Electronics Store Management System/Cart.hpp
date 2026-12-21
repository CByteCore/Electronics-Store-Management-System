#ifndef CART_HPP
#define CART_HPP

#include "Order.hpp"
#include "Product.hpp"

class Cart {
private:
    class Node {
    private:
        OrderItem* item;
        Node* next;
    public:
        Node(Product* p, int q) :  next(nullptr) {
            item = p->toOrderItem();
            item->quantity = q;
        }

        Node(Node& other) : item(other.getCartItem()), next(nullptr) {}

        ~Node() {delete item; next = nullptr;}

        OrderItem* getCartItem() {return item;}
        Node* getNext() {return next;}
        void setNext(Node *node) {next = node;}
    };

    Node *head = nullptr, *tail = nullptr;
    int itemCount = 0;

public:
    Cart() {}

    Cart(Cart& other) : itemCount(other.itemCount) {
        if (other.head == nullptr) return;
        head = new Node(*other.head);

        Node *curr = head;
        Node *other_curr = other.head;

        for (int i = 1; i < itemCount; i++) {
            curr->setNext(new Node(*other_curr->getNext()));
            curr = curr->getNext();
            other_curr = other_curr->getNext();
        }

        tail = curr;
    }

    ~Cart() {
        if (head == nullptr) return;
        Node *prev = head;
        Node *curr = head->getNext();

        for (int i = 0; i < (itemCount - 1); i++) {
            delete prev;
            prev = curr;
            curr = curr->getNext();
        }
        delete tail;
    }



    bool addProduct(Product& product, int quantity) {
        // Invalid quantity
        if (quantity <= 0) {
            cout << "Quantity must be greater than zero.\n";
            return false;
        }

        // Not enough stock (stock is reserved as items are added to the cart)
        if (quantity > product.getStock()) {
            cout << "Insufficient stock. Available: " << product.getStock() << "\n";
            return false;
        }

        // Item already in cart: just increase its quantity
        for (Node* current = head; current != nullptr; current = current->getNext()) {
            if (current->getCartItem()->productId == product.getId()) {
                current->getCartItem()->quantity += quantity;
                return true;
            }
        }

        Node* node = new Node(&product, quantity);

        // Empty Cart
        if (head == nullptr) {
            head = node;
            tail = node;
            itemCount++;
            return true;
        }

        // Item not in cart
        tail->setNext(node);
        tail = node;
        itemCount++;
        return true;
    }

    int removeProduct(string& productId, int quantity) {
        // Invalid quantity
        if (quantity <= 0) {
            cout << "Quantity must be greater than zero.\n";
            return 0;
        }

        Node* prev = nullptr;
        for (Node* current = head; current != nullptr; prev = current, current = current->getNext()) {
            OrderItem* item = current->getCartItem();
            if (item->productId != productId) { 
                continue;
            }

            // Removing fewer than in cart: just decrease its quantity
            if (quantity < item->quantity) {
                item->quantity -= quantity;
                return quantity;
            }

            int removed = item->quantity;

            // Removing all (or more): unlink the node
            if (prev == nullptr) {
                head = current->getNext();
            } else {
                prev->setNext(current->getNext());
            }
            if (current == tail) { 
                tail = prev;
            }

            delete item;
            delete current;
            itemCount--;
            return removed;
        }

        cout << "Product not found in cart.\n";
        return 0;
    }

    OrderItem* getItems() {
        OrderItem *items = new OrderItem[itemCount];
        int index = 0;
        for (Node *current = head; current != nullptr; current = current->getNext()) {
            items[index++] = *current->getCartItem();
        }

        return items;
    };

    const int& size() const { return itemCount; }

    void clear() {
        while (head != nullptr) {
            Node* next = head->getNext();
            delete head->getCartItem();
            delete head;
            head = next;
        }
        tail = nullptr;
        itemCount = 0;
    }

};

#endif

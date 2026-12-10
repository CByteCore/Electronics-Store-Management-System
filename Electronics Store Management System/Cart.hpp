#include "Product.hpp"

struct Node {
    Product product;
    Node *nextNode = nullptr;
};

class Cart {
    private:
    Node *head = nullptr, *tail = nullptr;
    int length = 0;
    
    public:
    Product[] getProducts() {
        Product p[];
        Node *node = head;
        for (int i = 0; i < length; i++) {
            p[i] = node->product;
            node = node->nextNode;
        }
        return p;
    }

    void addNode(int index, Node& node) {
        if (index < 0 || index > length) return;

        if (length > 0) { //Non-Empty List
            if (index != length){ //Insert at Middle
                node.nextNode = findNodeI(index);
            } else { //Insert at End
                tail = &node;
            }
        } else { //Empty List - Insert at Start
            head = &node;
            tail = &node;
        }

        length++;
    }

    void clear() {
        Node *current = head->nextNode, *parent = head;
        for (int i = 0; i < length; i++) {
            delete parent;
            parent = current;

            if (current != nullptr)
                current = parent->nextNode;
        }
    }

    Node* findNodeI(int i) {
        if (i < 0 || i > length) return nullptr;

        Node *node = head;

        for (int index = 0; index < length && index != i; index++) {
            node = node->nextNode;
        }
        return node;
    }

    int size() {return length;}
};
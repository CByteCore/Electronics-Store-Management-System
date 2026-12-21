#ifndef hashT
#define hashT  
#include <string>
#include <iostream>
class FileHandler;

template <typename T>
class HashTable {
private:
    static const int hashGroups = 101;
    struct Node {
        T rowData;
        Node* next;
        Node(const T& value, Node* n = nullptr) : rowData(value), next(n) {}
    };

    Node* table[hashGroups]{};
    int mySize;
public:

    HashTable() : mySize(0) {}

    ~HashTable() {
        clear();
    }

    void clear() {
        if (isEmpty()) return;
        for (int i = 0; i < hashGroups; i++) {
            Node* current = table[i];
            while (current != nullptr) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
            table[i] = nullptr;
        }
        mySize = 0;
    }

    HashTable(const HashTable& other) : mySize(other.mySize) {
        //handle empty source table
        if (other.mySize == 0) return;
        
        for (int i = 0; i < hashGroups; i++) {
            if (other.table[i] == nullptr) continue; //skip to the next i of the loop if bucket is empty
            
            //copy the first node of the bucket
            table[i] = new Node(other.table[i]->rowData);
            Node* last = table[i];

            //copy remaining bucket nodes
            Node* otherCurrent = other.table[i]->next;
            while (otherCurrent != nullptr) {
                last->next = new Node(otherCurrent->rowData);
                last = last->next;
                otherCurrent = otherCurrent->next;
            }
        }
    }

    HashTable& operator=(const HashTable& rhs) {
        if (this == &rhs) return *this; //prevent self-assignment

        clear();

        if (rhs.mySize == 0)  return *this; //handle empty source table

        mySize = rhs.mySize;
        for (int i = 0; i < hashGroups; i++) {
            if (rhs.table[i] == nullptr) continue; //skip to the next i of the loop if bucket is empty

            //copy the first node of the bucket
            table[i] = new Node(rhs.table[i]->rowData);
            Node* last = table[i];

            //copy remaining bucket nodes
            Node* otherCurrent = rhs.table[i]->next;
            while (otherCurrent != nullptr) {
                last->next = new Node(otherCurrent->rowData);
                last = last->next;
                otherCurrent = otherCurrent->next;
            }
        }
        return *this;
    }

    bool isEmpty() const {
        return mySize == 0;
    }

    unsigned int hashFunction(const std::string& id) const {
        unsigned int hash = 0;

        for (unsigned char c : id) {
            hash = c + (hash << 4) + (hash << 10) - hash;
        }
        return hash % hashGroups;
    }

    bool insertItem(const T& item) {
        std::string id = item.getId();
        if (id.empty()) {
            return false; // Invalid item, cannot insert
        }
        int hashValue = hashFunction(id);

        Node* current = table[hashValue];
        while (current != nullptr) {
            if (current->rowData.getId() == id) {
                return false;
            }
            current = current->next;
        }

        table[hashValue] = new Node(item, table[hashValue]);
        mySize++;
        return true;
    }

    bool removeItem(const std::string& id) {
        if (isEmpty()) return false;
        int hashValue = hashFunction(id);
        Node* current = table[hashValue];
        Node* prev = nullptr;

        while (current != nullptr) {
            if (current->rowData.getId() == id) {
                if (prev == nullptr) {
                    table[hashValue] = current->next;
                } else {
                    prev->next = current->next;
                }
                delete current;
                mySize--;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }

    T* searchTable(const std::string& id) {
        if (isEmpty()) return nullptr;

        int hashValue = hashFunction(id);
        Node* current = table[hashValue];
        while (current != nullptr) {
            if (current->rowData.getId() == id) {
                return &current->rowData;
            }
            current = current->next;
        }
        return nullptr;
    }

    void printTable() const {
        if (isEmpty()) return;

        for (int i = 0; i < hashGroups; i++) {
            if (table[i] == nullptr) continue; //skip to the next i of the loop if bucket is empty
            //std::cout << "---Bucket " << i << " ---\n";
			std::cout << "----------------------------------------------------------------------------------------------\n";
            Node* current = table[i];
            while (current != nullptr) {
                current->rowData.display();
                current = current->next;
            }
        }
    }

    //call only using product hashtables
    void printInStock() const {
        if (isEmpty()) return;
        for (int i = 0; i < hashGroups; i++) {
            if (table[i] == nullptr) continue;
            Node* current = table[i];
            while (current != nullptr) {
                if (current->rowData.getStock() > 0) {
                    current->rowData.display();
                }
                current = current->next;
            }
        }
    }

    //call only using product hashtables
    bool printByBrand(const std::string& brand) const {
        bool found = false;
        if (isEmpty()) return false;
        for (int i = 0; i < hashGroups; i++) {
            if (table[i] == nullptr) continue;
            Node* current = table[i];
            while (current != nullptr) {
                if (current->rowData.getBrand() == brand) {
                    current->rowData.display();
					found = true;
                }
                current = current->next;
            }
        }
        return found;
    }

    //call only using product hashtables
    void printLowStock(int threshold) const {
        if (isEmpty()) return;
        for (int i = 0; i < hashGroups; i++) {
            if (table[i] == nullptr) continue;
            Node* current = table[i];
            while (current != nullptr) {
                if (current->rowData.getStock() < threshold) {
                    current->rowData.display();
                }
                current = current->next;
            }
        }
    }

    //call only using order hashtables
    void printReceipt(const std::string& custId, double& total) const {
        total = 0.0;
        if (isEmpty()) return;
        for (int i = 0; i < hashGroups; i++) {
            if (table[i] == nullptr) continue;
            Node* current = table[i];
            while (current != nullptr) {
                if (current->rowData.getcustId() == custId) {
                    current->rowData.display();
                    total += current->rowData.getTotal();
                }
                current = current->next;
            }
        }
    }

    //call only for order hashtables
    int orderAmt(const std::string& custId) const {
        if (isEmpty()) return 0;
        int count = 0;
        for (int i = 0; i < hashGroups; i++) {
            if (table[i] == nullptr) continue;
            Node* current = table[i];
            while (current != nullptr) {
                if (current->rowData.getcustId() == custId) {
                    count++;
                }
                current = current->next;
            }
        }
        return count;
    }

    //call only for customer hashtables during registration
    bool userExists(const std::string& name, const std::string& email) const {
		if (isEmpty()) return false;

		for (int i = 0; i < hashGroups; i++) {
			if (table[i] == nullptr) continue;
			Node* current = table[i];
			while (current != nullptr) {
				if (current->rowData.getUserName() == name || current->rowData.getEmail() == email) {
					return true;
				}
				current = current->next;
			}
		}
        return false;
    }

    friend class FileHandler;
};
#endif /*hashT*/
#ifndef FILEHANDLER_HPP
#define FILEHANDLER_HPP

#include <fstream>
#include <sstream>
#include <string>
#include <cctype>
#include "HashTable.hpp"
#include "Product.hpp"
#include "Order.hpp"
#include "Admin.hpp"
using namespace std;

class FileHandler {
private:
    string productsFile;
    string customersFile;
    string ordersFile;

    // Removes trailing '\r' (Windows CRLF) and outer whitespace
    static string cleanField(string s) {
        while (!s.empty() && (s.back() == '\r' || s.back() == '\n')) {
            s.pop_back();
        }
        return s;
    }

    // Strips commas/newlines so user text doesn't corrupt CSV columns
    static string sanitizeCsv(string s) {
        for (char& c : s) {
            if (c == ',' || c == '\n' || c == '\r') {
                c = ' ';
            }
        }
        return s;
    }

    // Extracts trailing integer from IDs like "P1012" -> 1012, "C1003" -> 1003
    static int extractNumericId(const string& id) {
        size_t i = 0;
        while (i < id.size() && !isdigit(static_cast<unsigned char>(id[i]))) {
            ++i;
        }
        if (i == id.size()) return 0;
        try {
            return stoi(id.substr(i));
        }
        catch (...) {
            return 0;
        }
    }

public:
    FileHandler(const string& prodPath = "products.csv",
        const string& custPath = "customers.csv",
        const string& ordPath = "orders.csv")
        : productsFile(prodPath),
        customersFile(custPath),
        ordersFile(ordPath) {}

    /*--------------------------PRODUCTS--------------------------*/
	bool saveProducts(const HashTable<Product>& products) const {
    	ofstream out(productsFile, ios::out | ios::trunc);
        if (!out.is_open()) return false;

        out << "productId,brand,name,price,stock,warrantyMonths\n";
        for (int i = 0; i < HashTable<Product>::hashGroups; i++) {
			const auto* cur = products.table[i];
            while (cur !=  nullptr) {
				const Product& p = cur->rowData;
				out << sanitizeCsv(p.getId()) << ','
					<< sanitizeCsv(p.getBrand()) << ','
					<< sanitizeCsv(p.getProductName()) << ','
					<< p.getProductPrice() << ','
					<< p.getStock() << ','
					<< p.getWarrantyDur() << '\n';
				cur = cur->next;
			}
		}
    	return true;
    }

    bool loadProducts(HashTable<Product>& products, int& nextProductNumber) const {
        ifstream in(productsFile);
        if (!in.is_open()) return false;

        products.clear();
        int maxId = 1000;
        string line;
        bool firstLine = true;

        while (getline(in, line)) {
            line = cleanField(line);
            if (line.empty()) continue;

            if (firstLine) {
                firstLine = false;
                if (line.rfind("productId,", 0) == 0) continue; // skip header
            }

            stringstream ss(line);
            string id, brand, name, priceStr, stockStr, warrantyStr;

            if (!getline(ss, id, ',') ||
                !getline(ss, brand, ',') ||
                !getline(ss, name, ',') ||
                !getline(ss, priceStr, ',') ||
                !getline(ss, stockStr, ',') ||
                !getline(ss, warrantyStr, ',')) {
                continue;
            }

            try {
                double price = stod(priceStr);
                int stock = stoi(stockStr);
                int warranty = stoi(warrantyStr);

                products.insertItem(Product(name, id, price, stock, brand, warranty));

                int num = extractNumericId(id);
                if (num > maxId) maxId = num;
            }
            catch (...) {
                continue;
            }
        }

        nextProductNumber = maxId + 1;
        return true;
    }

    // ==================== CUSTOMERS ====================
    template <typename CustomerT>
    bool saveCustomers(const HashTable<CustomerT>& customers) const {
        ofstream out(customersFile, ios::out | ios::trunc);
        if (!out.is_open()) return false;

        out << "customerId,name,email,password\n";
        for (int i = 0; i < HashTable<CustomerT>::hashGroups; i++) {
			const auto* cur = customers.table[i];
            while (cur != nullptr) {
                const CustomerT& c = cur->rowData;
                out << sanitizeCsv(c.getId()) << ','
                    << sanitizeCsv(c.getName()) << ','
                    << sanitizeCsv(c.getEmail()) << ','
                    << sanitizeCsv(c.getPassword()) << '\n';
                cur = cur->next;
            }
        }
        return true;
    }

    template <typename CustomerT>
    bool loadCustomers(HashTable<CustomerT>& customers, int& nextCustomerNumber) const {
        ifstream in(customersFile);
        if (!in.is_open()) return false;

        customers.clear();
        int maxId = 1000;
        string line;
        bool firstLine = true;

        while (getline(in, line)) {
            line = cleanField(line);
            if (line.empty()) continue;

            if (firstLine) {
                firstLine = false;
                if (line.rfind("customerId,", 0) == 0) continue; // skip header
            }

            stringstream ss(line);
            string id, name, email, password;

            if (!getline(ss, id, ',') ||
                !getline(ss, name, ',') ||
                !getline(ss, email, ',') ||
                !getline(ss, password, ',')) {
                continue;
            }

            customers.insertItem(CustomerT(id, name, email, password));

            int num = extractNumericId(id);
            if (num > maxId) maxId = num;
        }

        nextCustomerNumber = maxId + 1;
        return true;
    }

    // ==================== ORDERS ====================
    // One CSV row per OrderItem; rows with the same orderId are merged into one Order
    bool saveOrders(const HashTable<Order>& orders) const {
        ofstream out(ordersFile, ios::out | ios::trunc);
        if (!out.is_open()) return false;

        out << "orderId,custId,productId,productName,quantity,unitPrice\n";
        for (int i = 0; i < HashTable<Order>::hashGroups; i++) {
            const auto* cur = orders.table[i];
            while (cur != nullptr) {
                const Order& ord = cur->rowData;
                const OrderItem* items = ord.getItems();
                int count = ord.getItemCount();
                for (int j = 0; j < count; ++j) {
                out << sanitizeCsv(ord.getId()) << ','
                    << sanitizeCsv(ord.getcustId()) << ','
                    << sanitizeCsv(items[j].productId) << ','
                    << sanitizeCsv(items[j].productName) << ','
                    << items[j].quantity << ','
                    << items[j].unitPrice << '\n';
                }
                cur = cur->next;
            }
        }
        return true;
    }

    bool loadOrders(HashTable<Order>& orders, int& nextOrderNumber) const {
        ifstream in(ordersFile);
        if (!in.is_open()) return false;

        orders.clear();
        int maxId = 0;
        string line;
        bool firstLine = true;

        while (getline(in, line)) {
            line = cleanField(line);
            if (line.empty()) continue;

            if (firstLine) {
                firstLine = false;
                if (line.rfind("orderId,", 0) == 0) continue; // skip header
            }

            stringstream ss(line);
            string orderId, custId, prodId, prodName, qtyStr, priceStr;

            if (!getline(ss, orderId, ',') ||
                !getline(ss, custId, ',') ||
                !getline(ss, prodId, ',') ||
                !getline(ss, prodName, ',') ||
                !getline(ss, qtyStr, ',') ||
                !getline(ss, priceStr, ',')) {
                continue;
            }

            try {
                int qty = stoi(qtyStr);
                double price = stod(priceStr);
                OrderItem newItem{ prodId, prodName, qty, price };

                Order* existing = orders.searchTable(orderId);
                if (existing == nullptr) {
                    orders.insertItem(Order(orderId, custId, &newItem, 1));
                }
                else {
                    // Append item to an existing multi-item order
                    int oldCount = existing->getItemCount();
                    const OrderItem* oldItems = existing->getItems();
                    OrderItem* combined = new OrderItem[oldCount + 1];
                    for (int i = 0; i < oldCount; ++i) {
                        combined[i] = oldItems[i];
                    }
                    combined[oldCount] = newItem;
                    *existing = Order(orderId, custId, combined, oldCount + 1);
                    delete[] combined;
                }

                int num = extractNumericId(orderId);
                if (num > maxId) maxId = num;
            }
            catch (...) {
                continue;
            }
        }

        nextOrderNumber = maxId + 1;
        return true;
    }

    // ==================== CONVENIENCE WRAPPERS ====================
    template <typename CustomerT>
    void loadAll(HashTable<Product>& products, int& nextProductNumber,
        HashTable<CustomerT>& customers, int& nextCustomerNumber,
        HashTable<Order>& orders, int& nextOrderNumber) const {
        if (!loadProducts(products, nextProductNumber)) {
            // First-run fallback: seed the 12 default products from Admin
            Admin::loadInitialProducts(products);
            nextProductNumber = 1013;
            saveProducts(products);
        }
        loadCustomers(customers, nextCustomerNumber);
        loadOrders(orders, nextOrderNumber);
    }

    template <typename CustomerT>
    void saveAll(const HashTable<Product>& products,
        const HashTable<CustomerT>& customers,
        const HashTable<Order>& orders) const {
        saveProducts(products);
        saveCustomers(customers);
        saveOrders(orders);
    }
};

#endif /*FileHandler*/
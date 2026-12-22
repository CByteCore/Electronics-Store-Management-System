#ifndef FILEHANDLER_HPP
#define FILEHANDLER_HPP

#include <fstream>
#include <iomanip>
#include <string>
#include <cctype>
#include "HashTable.hpp"
#include "Product.hpp"
#include "Customer.hpp"
#include "Order.hpp"
#include "Admin.hpp"

class FileHandler {
public:
    static constexpr const char* PRODUCTS_FILE = "products.csv";
    static constexpr const char* CUSTOMERS_FILE = "customers.csv";
    static constexpr const char* ORDERS_FILE = "orders.csv";
    static constexpr const char* ADMINS_FILE = "admins.csv";

    // Call once at program start.
    //  - products.csv missing -> seeds the 12 default products and saves them
    //  - admins.csv missing/empty -> creates the default admin (A1 / admin) and saves it
    //  - customers.csv / orders.csv missing -> start empty (created on first save)
    // Also moves Customer's static ID counter past the highest loaded customer ID.
    static void loadAll(HashTable<Product>& products, int& nextProductNumber,
        HashTable<Customer>& customers, int& nextCustomerNumber,
        HashTable<Order>& orders, int& nextOrderNumber,
        HashTable<Admin>& admins) {
        if (!loadProducts(PRODUCTS_FILE, products, &nextProductNumber)) {
            products.clear();
            Admin::loadInitialProducts(products);
            nextProductNumber = 1013;
            saveProducts(PRODUCTS_FILE, products);
        }
        if (!loadCustomers(CUSTOMERS_FILE, customers, &nextCustomerNumber)) {
            nextCustomerNumber = 1001;
            Customer::setNextId(1001);
        }
        if (!loadOrders(ORDERS_FILE, orders, &nextOrderNumber)) {
            nextOrderNumber = 1;
        }
        if (!loadAdmins(ADMINS_FILE, admins) || admins.isEmpty()) {
            admins.insertItem(Admin());
            saveAdmins(ADMINS_FILE, admins);
        }
    }

    // Call before exiting.
    static void saveAll(const HashTable<Product>& products,
        const HashTable<Customer>& customers,
        const HashTable<Order>& orders,
        const HashTable<Admin>& admins) {
        saveProducts(PRODUCTS_FILE, products);
        saveCustomers(CUSTOMERS_FILE, customers);
        saveOrders(ORDERS_FILE, orders);
        saveAdmins(ADMINS_FILE, admins);
    }

    static bool saveProducts(const char* path, const HashTable<Product>& pht) {
        std::ofstream out(path);
        if (!out.is_open()) return false;

        out << "id,brand,name,price,stock,warranty_months\n";
        out << std::fixed << std::setprecision(2);
        if (pht.isEmpty()) return out.good();

        for (int i = 0; i < HashTable<Product>::hashGroups; ++i) {
            const auto* curr = pht.table[i];
            while (curr != nullptr) {
                const Product& p = curr->rowData;
                out << escapeCsv(p.getId()) << ','
                    << escapeCsv(p.getBrand()) << ','
                    << escapeCsv(p.getProductName()) << ','
                    << p.getProductPrice() << ','
                    << p.getStock() << ','
                    << p.getWarrantyDur() << '\n';
                curr = curr->next;
            }
        }
        return out.good();
    }

    static bool loadProducts(const char* path,
        HashTable<Product>& pht,
        int* nextProductNumber = nullptr,
        bool clearExisting = true) {
        std::ifstream in(path);
        if (!in.is_open()) return false;

        std::string line;
        bool firstLine = true;

        if (clearExisting) pht.clear();
        int maxId = 1000;

        while (nextDataRow(in, line, firstLine)) {
            constexpr int kCols = 6;
            std::string cols[kCols];
            if (splitCsvLine(line, cols, kCols) != kCols) continue;

            try {
                double price = std::stod(cols[3]);
                int stock = std::stoi(cols[4]);
                int warranty = std::stoi(cols[5]);
                if (cols[0].empty() || price < 0.0 || stock < 0 || warranty < 0) continue;

                Product p(cols[2], cols[0], price, stock, cols[1], warranty);
                pht.insertItem(p);

                int num = extractNumericId(cols[0]);
                if (num > maxId) maxId = num;
            }
            catch (...) {
                continue;
            }
        }

        if (nextProductNumber != nullptr) *nextProductNumber = maxId + 1;
        return true;
    }

    // Needs Customer(id, name, email, password), getPassword() and Customer::setNextId(int).
    static bool saveCustomers(const char* path, const HashTable<Customer>& cht) {
        std::ofstream out(path);
        if (!out.is_open()) return false;

        out << "id,name,email,password\n";
        if (cht.isEmpty()) return out.good();

        for (int i = 0; i < HashTable<Customer>::hashGroups; ++i) {
            const auto* curr = cht.table[i];
            while (curr != nullptr) {
                const Customer& c = curr->rowData;
                out << escapeCsv(c.getId()) << ','
                    << escapeCsv(c.getUserName()) << ','
                    << escapeCsv(c.getEmail()) << ','
                    << escapeCsv(c.getPassword()) << '\n';
                curr = curr->next;
            }
        }
        return out.good();
    }

    static bool loadCustomers(const char* path,
        HashTable<Customer>& cht,
        int* nextCustomerNumber = nullptr,
        bool clearExisting = true) {
        std::ifstream in(path);
        if (!in.is_open()) return false;

        std::string line;
        bool firstLine = true;

        if (clearExisting) cht.clear();
        int maxId = 1000;          // customer IDs start at C1001

        while (nextDataRow(in, line, firstLine)) {
            constexpr int kCols = 4;   // id, name, email, password
            std::string cols[kCols];
            if (splitCsvLine(line, cols, kCols) != kCols) continue;

            cht.insertItem(Customer(cols[0], cols[1], cols[2], cols[3]));

            int num = extractNumericId(cols[0]);
            if (num > maxId) maxId = num;
        }

        if (nextCustomerNumber != nullptr) *nextCustomerNumber = maxId + 1;
        Customer::setNextId(maxId + 1);   // new customers must not reuse a loaded ID
        return true;
    }

    static bool saveOrders(const char* path, const HashTable<Order>& oht) {
        std::ofstream out(path);
        if (!out.is_open()) return false;

        out << "order_id,cust_id,product_id,product_name,quantity,unit_price\n";
        out << std::fixed << std::setprecision(2);
        if (oht.isEmpty()) return out.good();

        for (int i = 0; i < HashTable<Order>::hashGroups; ++i) {
            for (const auto* curr = oht.table[i]; curr != nullptr; curr = curr->next) {
                const Order& ord = curr->rowData;
                const OrderItem* items = ord.getItems();
                int count = ord.getItemCount();
                for (int j = 0; j < count; ++j) {
                    out << escapeCsv(ord.getId()) << ','
                        << escapeCsv(ord.getcustId()) << ','
                        << escapeCsv(items[j].productId) << ','
                        << escapeCsv(items[j].productName) << ','
                        << items[j].quantity << ','
                        << items[j].unitPrice << '\n';
                }
            }
        }
        return out.good();
    }

    static bool loadOrders(const char* path,
        HashTable<Order>& oht,
        int* nextOrderNumber = nullptr,
        bool clearExisting = true) {
        std::ifstream in(path);
        if (!in.is_open()) return false;

        std::string line;
        bool firstLine = true;

        if (clearExisting) oht.clear();
        int maxId = 0;

        while (nextDataRow(in, line, firstLine)) {
            constexpr int kCols = 6;
            std::string cols[kCols];
            if (splitCsvLine(line, cols, kCols) != kCols) continue;

            try {
                int qty = std::stoi(cols[4]);
                double price = std::stod(cols[5]);
                if (cols[0].empty() || cols[1].empty() || cols[2].empty() || qty <= 0 || price < 0.0) continue;
                OrderItem item{ cols[2], cols[3], qty, price };

                Order* existing = oht.searchTable(cols[0]);
                if (existing == nullptr) {
                    oht.insertItem(Order(cols[0], cols[1], &item, 1));
                }
                else {
                    int oldCount = existing->getItemCount();
                    const OrderItem* oldItems = existing->getItems();
                    OrderItem* combined = new OrderItem[oldCount + 1];
                    for (int j = 0; j < oldCount; ++j) combined[j] = oldItems[j];
                    combined[oldCount] = item;
                    *existing = Order(cols[0], cols[1], combined, oldCount + 1);
                    delete[] combined;
                }

                int num = extractNumericId(cols[0]);
                if (num > maxId) maxId = num;
            }
            catch (...) {
                continue;
            }
        }

        if (nextOrderNumber != nullptr) *nextOrderNumber = maxId + 1;
        return true;
    }

    static bool saveAdmins(const char* path, const HashTable<Admin>& aht) {
        std::ofstream out(path);
        if (!out.is_open()) return false;

        out << "id,username,password\n";
        if (aht.isEmpty()) return out.good();

        for (int i = 0; i < HashTable<Admin>::hashGroups; ++i) {
            const auto* curr = aht.table[i];
            while (curr != nullptr) {
                const Admin& a = curr->rowData;
                out << escapeCsv(a.getId()) << ','
                    << escapeCsv(a.getUsername()) << ','
                    << escapeCsv(a.getPassword()) << '\n';
                curr = curr->next;
            }
        }
        return out.good();
    }

    static bool loadAdmins(const char* path,
        HashTable<Admin>& aht,
        bool clearExisting = true) {
        std::ifstream in(path);
        if (!in.is_open()) return false;

        std::string line;
        bool firstLine = true;

        if (clearExisting) aht.clear();

        while (nextDataRow(in, line, firstLine)) {
            constexpr int kCols = 3;
            std::string cols[kCols];
            if (splitCsvLine(line, cols, kCols) != kCols) continue;

            aht.insertItem(Admin(cols[0], cols[1], cols[2]));
        }
        return true;
    }

private:
    static std::string escapeCsv(const std::string& value) {
        if (value.find_first_of(",\"\n\r") == std::string::npos) return value;

        std::string escaped = "\"";
        for (size_t i = 0; i < value.size(); ++i) {
            if (value[i] == '"') escaped += "\"\"";
            else escaped += value[i];
        }
        escaped += '"';
        return escaped;
    }

    static bool nextDataRow(std::ifstream& in, std::string& line, bool& firstLine) {
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            if (firstLine) {
                firstLine = false;
                if (line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3);
                if (isHeaderRow(line)) continue;
            }
            return true;
        }
        return false;
    }

    static bool isHeaderRow(const std::string& line) {
        std::string first = line.substr(0, line.find(','));
        std::string key;
        for (size_t i = 0; i < first.size(); ++i) {
            if (first[i] != '_') key += static_cast<char>(std::tolower(static_cast<unsigned char>(first[i])));
        }
        return key == "id" || key == "productid" || key == "customerid" ||
            key == "orderid" || key == "adminid";
    }

    // Returns the TOTAL number of fields in the line (stores at most maxCols of them),
    // so callers can reject rows with too few OR too many columns.
    static int splitCsvLine(const std::string& line, std::string outCols[], int maxCols) {
        int count = 0;
        std::string current;
        bool inQuotes = false;

        for (size_t i = 0; i < line.size(); ++i) {
            char c = line[i];
            if (c == '"') {
                if (inQuotes && i + 1 < line.size() && line[i + 1] == '"') {
                    current += '"';
                    ++i;
                }
                else {
                    inQuotes = !inQuotes;
                }
            }
            else if (c == ',' && !inQuotes) {
                if (count < maxCols) outCols[count] = current;
                ++count;
                current.clear();
            }
            else {
                current += c;
            }
        }
        if (count < maxCols) outCols[count] = current;
        return count + 1;
    }

    static int extractNumericId(const std::string& id) {
        size_t i = 0;
        while (i < id.size() && !std::isdigit(static_cast<unsigned char>(id[i]))) {
            ++i;
        }
        if (i == id.size()) return 0;

        size_t end = i;
        while (end < id.size() && std::isdigit(static_cast<unsigned char>(id[end]))) {
            ++end;
        }
        try {
            return std::stoi(id.substr(i, end - i));
        }
        catch (...) {
            return 0;
        }
    }
};

#endif
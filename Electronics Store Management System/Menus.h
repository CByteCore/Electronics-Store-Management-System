#ifndef MENUS_H
#define MENUS_H

#include <iostream>
#include <string>
#include <limits>
#include "hashTable.hpp"
#include "Product.hpp"
using namespace std;


inline void loadInitialProducts(HashTable<Product>& products)
{
	products.insertItem(Product("Television", "P1001", 13.0, 12, "Samsung", 12));
	products.insertItem(Product("Digital Camera", "P1002", 16.0, 19, "Sony", 6));
	products.insertItem(Product("Headphones", "P1003", 19.0, 26,"JoyRoom" ,6));
	products.insertItem(Product("Bluetooth Speaker", "P1004", 22.0, 9, "JoyRoom", 3));
	products.insertItem(Product("Printer", "P1005", 25.0, 16, "Canon", 6));
	products.insertItem(Product("Tablet", "P1006", 28.0, 23, "APPLE", 12));
	products.insertItem(Product("Router", "P1007", 31.0, 6, "WE", 6));
	products.insertItem(Product("Monitor", "P1008", 34.0, 13, "DELL", 12));
	products.insertItem(Product("Projector", "P1009", 37.0, 20, "Sony", 6));
	products.insertItem(Product("Game Console", "P1010", 40.0, 27, "XBOX", 24));
	products.insertItem(Product("Keyboard", "P1011", 43.0, 10, "Logitech", 3));
	products.insertItem(Product("Power bank", "P1012", 46.0, 17, "Anker", 3));
}

inline bool adminLogin()
{
	const string ADMIN_USER = "admin";
	const string ADMIN_PASSWORD = "123456789";
	for (int attempt = 1; attempt <= 5; attempt++)
	{
		string user, password;
		cout << "enter your username " << endl;
		cin >> user;
		cout << "enter your password" << endl;
		cin >> password;
		if (user == ADMIN_USER && password == ADMIN_PASSWORD)
		{
			cout << "login successful" << endl;
			return true;
		}
		else
		{
			cout << "invalid attemps , Attempts left " << 5 - attempt << endl;
		}
	}
	return false;

	}

inline void adminMenu(HashTable<Product>& products)
{
	int choice;
	do {
		cout << "\n===== ADMIN MENU =====" << endl
			<< "1. Display products" << endl
			<< "2. Adjust product" << endl
			<< "3. Delete product" << endl
			<< "4. Add product" << endl
			<< "5. Low Stock Report" <<endl
			<< "6. Customer Order Report" <<endl
			<< "0. Logout" << endl
			<< "Choice: " << endl;
		if (!(cin >> choice)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			choice = -1;
		}

		switch (choice)
		{
		case 1:
			products.printTable();
			break;
		case 2:
		{
			string Id;
			cout << "enter the id you want to adjust" << endl;
			cin >> Id;
			Product* p = products.searchTable(Id);
			if (p == nullptr)
			{
				cout << "product not found" << endl;
				break;
			}
			cout << "the current product is " << endl;
			p->display();
			int field;
			cout << "What do you want to change?" << endl
				<< "1. Name" << endl
				<< "2. Brand" << endl
				<< "3. Price" << endl
				<< "4. Stock" << endl
				<< "Choice: ";
			if (!(cin >> field))
			{
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				field = -1;
			}
			switch (field)
			{
			case 1:
			{
				string name;
				cout << "set new product name" << endl;
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				getline(cin, name);
				p->setProductName(name);
				break;
			}

			case 2:
			{
				string brand;
				cout << "set new brand name" << endl;
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				getline(cin, brand);
				p->setProductBrand(brand);
				break;
			}

			case 3:
			{
				double price;
				cout << "New price: ";
				if (!(cin >> price) || price < 0) {
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');
					cout << "Invalid price.\n";
					break;
				}
				p->setProductPrice(price);
				break;

			}
			case 4:
			{
				int stock;
				cout << "set new stock amount" << endl;
				if (!(cin >> stock) || (stock < 0))
				{
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');
					cout << "Invalid stock.\n";
					break;
				}
				p->setProductStock(stock);
				break;
			}
			default:
				cout << "Invalid choice" << endl;
				break;
			}

			cout << "Updated product" << endl;;
			p->display();
			break;
		}
		case 3:
		{
			string id;
			cout << "enter id that you want to remove " << endl;
			cin >> id;
			if (products.removeItem(id))
			{
				cout << "product has been deleted" << endl;
			}
			else
			{
				cout << "product not deleted" << endl;
			}
			break;
		} 
		}
		} while (choice != 0);
		}
#endif 
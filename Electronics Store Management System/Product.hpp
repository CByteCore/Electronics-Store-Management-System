#ifndef PRODUCT_HPP
#define PRODUCT_HPP
#include <iostream>
#include <string>
using namespace std;
#include "Order.hpp"
class Product
{
private:
	string ProductBrand;
	string ProductName;
	string ProductId;
	double ProductPrice;
	int ProductStock;
	int WarrantyDur;
public :
	Product() = default;

	Product(string ProductName, string ProductId, double ProductPrice, int ProductStock,string ProductBrand,int WarrantyDur){
		this->ProductName = ProductName;
		this->ProductId = ProductId;
		this->ProductPrice = ProductPrice;
		this->ProductStock = ProductStock;
		this->ProductBrand = ProductBrand;
		this->WarrantyDur = WarrantyDur;
	}

	void setWarrantyDur(int WD){
		WarrantyDur = WD;
	}

	void setProductBrand(string PB){
		ProductBrand = PB;
	}

	void setProductName(string PN){
		ProductName = PN;
	}
	
	void setProductId(string PID){
		ProductId = PID;
	}

	void setProductPrice(double PP){
		ProductPrice = PP;
	}

	void setProductStock(int PS){
		ProductStock = PS;
	}

	string getProductName() const{
		return ProductName;
	}

	string getId () const{
		return ProductId;
	}

	double getProductPrice() const{
		return ProductPrice;
	}

	int getStock() const{
		return ProductStock;
	}

	string getBrand() const{
		return ProductBrand;
	}

	int getWarrantyDur() const{
		return WarrantyDur;
	}

	void display() const {
		cout << ProductId << " | " << ProductBrand << " | " << ProductName
			<< " | " << ProductPrice << " EGP | Stock: " << ProductStock << "Warranty duration in months " << "|" << WarrantyDur << endl;
	}

	OrderItem* toOrderItem() {
		OrderItem *item = new OrderItem;
		item->productId = this->getId();
		item->productName = this->getProductName();
		item->unitPrice = this->getProductPrice();
		item->quantity = -1;
		return item;
	}
};
#endif
#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

class Product {
private:
    std::string productID;
    std::string name;
    std::string category;

    long long purchasePrice; // Price in ngwee
    long long sellingPrice;  // Price in ngwee

    int quantity;
    int minimumStock;

public:
    Product();

    Product(const std::string& id,
            const std::string& productName,
            const std::string& productCategory,
            long long costPrice,
            long long salePrice,
            int stock,
            int minStock);

    std::string getProductID() const;
    std::string getName() const;
    std::string getCategory() const;

    long long getPurchasePrice() const;
    long long getSellingPrice() const;

    int getQuantity() const;
    int getMinimumStock() const;

    void setName(const std::string& newName);
    void setCategory(const std::string& newCategory);
    void setPurchasePrice(long long price);
    void setSellingPrice(long long price);
    void setQuantity(int newQuantity);
    void setMinimumStock(int minStock);

    void displayProduct() const;
};

#endif

#include "Product.h"
#include <iostream>
#include <iomanip>

int main() {
    Product product(
        "P001",
        "Cooking Oil",
        "Groceries",
        4500,
        5500,
        30,
        5
    );

    std::cout << "\n========== SMARTBIZ PRODUCT TEST ==========\n";

    std::cout << "Product ID: " << product.getProductID() << '\n';
    std::cout << "Product Name: " << product.getName() << '\n';
    std::cout << "Category: " << product.getCategory() << '\n';

    std::cout << "Purchase Price: K"
              << std::fixed << std::setprecision(2)
              << product.getPurchasePrice() / 100.0 << '\n';

    std::cout << "Selling Price: K"
              << product.getSellingPrice() / 100.0 << '\n';

    std::cout << "Available Stock: " << product.getQuantity() << '\n';
    std::cout << "Minimum Stock: " << product.getMinimumStock() << '\n';

    std::cout << "\nProduct details:\n";
    product.displayProduct();

    std::cout << "\nProduct class test completed successfully!\n";

    return 0;
}

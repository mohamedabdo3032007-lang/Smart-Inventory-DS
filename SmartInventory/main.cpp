#include <iostream>
#include "models/Product.h"

int main() {
    Product p("1001", "Laptop Dell", "Electronics", 25000.0, 10);
    std::cout << "Smart Inventory System Initialized!\n";
    std::cout << "Sample Product: " << p.name << " | Stock: " << p.quantity << std::endl;
    return 0;
}
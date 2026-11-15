#pragma once
#pragma once
#include <string>

struct Product {
    std::string sku;        // Unique Barcode / ID
    std::string name;       // Product Name
    std::string category;   // Product Category
    double price;           // Unit Price
    int quantity;           // Current Stock Quantity
    int minThreshold;       // Alert limit for Low Stock

    Product() : sku(""), name(""), category(""), price(0.0), quantity(0), minThreshold(5) {}

    Product(std::string s, std::string n, std::string c, double p, int q, int minT = 5)
        : sku(s), name(n), category(c), price(p), quantity(q), minThreshold(minT) {
    }
};
#pragma once
#pragma once
#include <fstream>
#include <sstream>
#include <string>
#include "../models/Product.h"

class FileManager {
public:

    static bool saveToCSV(const std::string& filename, Product* arr, int count) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        file << "SKU,Name,Category,Price,Quantity,MinThreshold\n";

        for (int i = 0; i < count; i++) {
            file << arr[i].sku << ","
                << arr[i].name << ","
                << arr[i].category << ","
                << arr[i].price << ","
                << arr[i].quantity << ","
                << arr[i].minThreshold << "\n";
        }

        file.close();
        return true;
    }

    static bool loadFromCSV(const std::string& filename, Product*& outArr, int& outCount) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            outArr = nullptr;
            outCount = 0;
            return false;
        }

        std::string line;
     
        if (!std::getline(file, line)) {
            outArr = nullptr;
            outCount = 0;
            file.close();
            return true;
        }

        int validLines = 0;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                validLines++;
            }
        }

        if (validLines == 0) {
            outArr = nullptr;
            outCount = 0;
            file.close();
            return true;
        }

        file.clear();
        file.seekg(0, std::ios::beg);
        std::getline(file, line);

        outArr = new Product[validLines];
        outCount = 0;

        while (std::getline(file, line) && outCount < validLines) {
            if (line.empty()) continue;

            std::stringstream ss(line);
            std::string sku, name, category, priceStr, qtyStr, thresholdStr;

            std::getline(ss, sku, ',');
            std::getline(ss, name, ',');
            std::getline(ss, category, ',');
            std::getline(ss, priceStr, ',');
            std::getline(ss, qtyStr, ',');
            std::getline(ss, thresholdStr, ',');

            try {
                double price = std::stod(priceStr);
                int quantity = std::stoi(qtyStr);
                int minThreshold = thresholdStr.empty() ? 5 : std::stoi(thresholdStr);

                outArr[outCount] = Product(sku, name, category, price, quantity, minThreshold);
                outCount++;
            }
            catch (...) {
                continue;
            }
        }

        file.close();
        return true;
    }
};
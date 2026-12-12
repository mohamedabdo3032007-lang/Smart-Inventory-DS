#pragma once
#include <fstream>
#include <sstream>
#include <string>
#include "../models/Product.h"  // علشان نستخدم struct Product 
using namespace std;

class FileManager {
public:

	static bool saveToCSV(const string& filename, const Product* arr, int count) { // علشان نحفظ البيانات في ملف CSV
		ofstream file(filename); // فتح الملف للكتابة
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

	static bool loadFromCSV(const string& filename, Product*& outArr, int& outCount) { // علشان نقرا البيانات من ملف CSV
		outArr = nullptr; 
        outCount = 0;

		ifstream file(filename); 
        if (!file.is_open()) { 
            return false;
        }

        string line;

        if (!getline(file, line)) {
            file.close();
            return true;
        }

		int validLines = 0; //عدد سطور البيانات الصحيحة
		while (getline(file, line)) {//ابدء من اول سطر البيانات
			if (!line.empty()) {//تجاهل السطور الفاضيه 
                validLines++;
            }
        }

		if (validLines == 0) {// لو مفيش بيانات صحيحه
            file.close();
            return true;
        }

        file.clear();
        file.seekg(0, ios::beg);
        getline(file, line);

		outArr = new Product[validLines]; // تخصيص مصفوفة جديدة لتخزين المنتجات

		while (getline(file, line) && outCount < validLines) { // قراءة كل سطر من الملف
            if (line.empty()) continue;

            stringstream ss(line);
            string sku, name, category, priceStr, qtyStr, thresholdStr;

            getline(ss, sku, ',');
            getline(ss, name, ',');
            getline(ss, category, ',');
            getline(ss, priceStr, ',');
            getline(ss, qtyStr, ',');
            getline(ss, thresholdStr, ',');

            try {
                double price = stod(priceStr);
                int quantity = stoi(qtyStr);
                int minThreshold = thresholdStr.empty() ? 5 : stoi(thresholdStr);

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
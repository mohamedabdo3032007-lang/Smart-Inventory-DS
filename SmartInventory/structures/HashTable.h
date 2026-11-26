#pragma once#pragma once
#include <string>
#include "../models/Product.h"

// عقدة القائمة المرتبطة اليدوية لحل التصادمات (Separate Chaining)
struct HashNode {
    Product data;
    HashNode* next;

    HashNode(const Product& p) : data(p), next(nullptr) {}
};

class HashTable {
private:
    static const int TABLE_SIZE = 101; // عدد أولي لتقليل التصادمات (Collisions)
    HashNode* table[TABLE_SIZE];
    int itemCount;

  
    int hashFunction(const std::string& sku) const {
        unsigned long hash = 5381;
        for (size_t i = 0; i < sku.length(); i++) {
            hash = ((hash << 5) + hash) + sku[i]; // hash * 33 + c
        }
        return hash % TABLE_SIZE;
    }

public:
    HashTable() : itemCount(0) {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = nullptr;
        }
    }

    // Destructor لتحرير الذاكرة بالكامل ومنع Memory Leaks
    ~HashTable() {
        clear();
    }

    // إضافة منتج جديد أو تحديث بياناته لو الـ SKU موجود مسبقاً - O(1)
    void insert(const Product& product) {
        int index = hashFunction(product.sku);
        HashNode* current = table[index];

        while (current != nullptr) {
            if (current->data.sku == product.sku) {
                current->data = product; // تحديث المنتج الموجود
                return;
            }
            current = current->next;
        }

        // إدراج العقدة الجديدة في بداية السلسلة (Head Insertion - O(1))
        HashNode* newNode = new HashNode(product);
        newNode->next = table[index];
        table[index] = newNode;
        itemCount++;
    }

    // البحث السريع عن منتج باستخدام الـ SKU - O(1)
    Product* search(const std::string& sku) {
        int index = hashFunction(sku);
        HashNode* current = table[index];

        while (current != nullptr) {
            if (current->data.sku == sku) {
                return &(current->data);
            }
            current = current->next;
        }
        return nullptr; // المنتج غير موجود
    }

    // حذف منتج باستخدام الـ SKU - O(1)
    bool remove(const std::string& sku) {
        int index = hashFunction(sku);
        HashNode* current = table[index];
        HashNode* prev = nullptr;

        while (current != nullptr) {
            if (current->data.sku == sku) {
                if (prev == nullptr) {
                    table[index] = current->next;
                }
                else {
                    prev->next = current->next;
                }
                delete current;
                itemCount--;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }

    // تحديث كمية منتج مباشرة - O(1)
    bool updateQuantity(const std::string& sku, int newQuantity) {
        Product* p = search(sku);
        if (p != nullptr) {
            p->quantity = newQuantity;
            return true;
        }
        return false;
    }

    // استخراج كل المنتجات في مصفوفة ديناميكية (مفيدة للـ MergeSort و FileManager)
    Product* getAllProducts(int& outCount) const {
        outCount = itemCount;
        if (itemCount == 0) {
            return nullptr;
        }

        Product* arr = new Product[itemCount];
        int idx = 0;

        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* current = table[i];
            while (current != nullptr) {
                arr[idx++] = current->data;
                current = current->next;
            }
        }
        return arr;
    }

    int size() const {
        return itemCount;
    }

    bool isEmpty() const {
        return itemCount == 0;
    }

    void clear() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* current = table[i];
            while (current != nullptr) {
                HashNode* temp = current;
                current = current->next;
                delete temp;
            }
            table[i] = nullptr;
        }
        itemCount = 0;
    }
};
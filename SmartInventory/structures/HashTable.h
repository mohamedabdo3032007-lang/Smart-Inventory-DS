#pragma once
#include <string>
#include "../models/Product.h"


struct HashNode {
    Product data;
    HashNode* next;

    HashNode(const Product& p) : data(p), next(nullptr) {}
};

class HashTable {
private:
    static const int TABLE_SIZE = 101; // رقم أولي عشان يقلل التصادمات مع %
    HashNode* table[TABLE_SIZE];
    int itemCount;

    // djb2 hash عشان نحول الـ sku لـ index جوه الجدول
    int hashFunction(const std::string& sku) const {
        unsigned long hash = 5381;
        for (size_t i = 0; i < sku.length(); i++) {
            unsigned char c = static_cast<unsigned char>(sku[i]); // تفادي القيم السالبة مع char
            hash = ((hash << 5) + hash) + c;
        }
        return static_cast<int>(hash % TABLE_SIZE);
    }

public:
    HashTable() : itemCount(0) {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = nullptr;
        }
    }

    ~HashTable() {
        clear();
    }

    void insert(const Product& product) {
        int index = hashFunction(product.sku);
        HashNode* current = table[index];

        // لو المنتج موجود نحدث بياناته بدل ما نكرره
        while (current != nullptr) {
            if (current->data.sku == product.sku) {
                current->data = product;
                return;
            }
            current = current->next;
        }

        // separate chaining: بنحط النود الجديدة في أول الليستة
        HashNode* newNode = new HashNode(product);
        newNode->next = table[index];
        table[index] = newNode;
        itemCount++;
    }

    Product* search(const std::string& sku) {
        int index = hashFunction(sku);
        HashNode* current = table[index];

        while (current != nullptr) {
            if (current->data.sku == sku) {
                return &(current->data);
            }
            current = current->next;
        }
        return nullptr;
    }

    bool remove(const std::string& sku) {
        int index = hashFunction(sku);
        HashNode* current = table[index];
        HashNode* prev = nullptr; // بنحتاجه عشان نوصل اللي قبل المحذوف باللي بعده

        while (current != nullptr) {
            if (current->data.sku == sku) {
                if (prev == nullptr) {
                    table[index] = current->next; // حذف أول نود في الـ bucket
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

    bool updateQuantity(const std::string& sku, int newQuantity) {
        if (newQuantity < 0) {
            return false;
        }
        Product* p = search(sku);
        if (p != nullptr) {
            p->quantity = newQuantity;
            return true;
        }
        return false;
    }

    // لازم اللي ينادي الدالة يعمل delete[] بعد ما يخلص من المصفوفة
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
                HashNode* temp = current; // نحفظ النود قبل ما نحرك current عشان منضيعش عنوانها
                current = current->next;
                delete temp;
            }
            table[i] = nullptr;
        }
        itemCount = 0;
    }
};
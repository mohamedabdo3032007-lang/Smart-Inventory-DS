#pragma once
#include <string>
#include "models/Product.h"

class MinHeap {
private:
    Product* heapArray;
    int capacity;
    int heapSize;

    // ÇÒÇí ÇÌíÈ ãßÇä ÇáÇÈ æÇáÇÈäÇÁ İ ÇáãÕİæİÉ
    int parent(int i) const { return (i - 1) / 2; }
    int leftChild(int i) const { return (2 * i) + 1; }
    int rightChild(int i) const { return (2 * i) + 2; }

    // İ ßá ãÑÉ ÈÖÇÚİ ÍÌã ÇáãÕİæİÉ æäãÓÍ ÇáŞÏíã æäÈÏÃ İ ÇáÌÏíÏ
    void resize() {
        int newCapacity = capacity * 2;
        Product* newArray = new Product[newCapacity];
        for (int i = 0; i < heapSize; i++) {
            newArray[i] = heapArray[i];
        }
        delete[] heapArray;
        heapArray = newArray;
        capacity = newCapacity;
    }

    // ÅÚÇÏÉ ÊÑÊíÈ ÇáÚäÕÑ áÃÚáì ááÍİÇÙ Úáì ÎÇÕíÉ Min-Heap (ÇáÃŞá ßãíÉ İí ÇáŞãÉ)
    void heapifyUp(int index) {
        while (index != 0 && heapArray[parent(index)].quantity > heapArray[index].quantity) {
            Product temp = heapArray[index];
            heapArray[index] = heapArray[parent(index)];
            heapArray[parent(index)] = temp;
            index = parent(index);
        }
    }

    // ÌæÇ ÇááæÈ ÈäÚãá swap İ Çá index ÈíÈŞí ãßÇä Çá parent æäßÑÑ 
    void heapifyDown(int index) {
        int smallest = index;
        int left = leftChild(index);
        int right = rightChild(index);

        if (left < heapSize && heapArray[left].quantity < heapArray[smallest].quantity) {
            smallest = left;
        }
        if (right < heapSize && heapArray[right].quantity < heapArray[smallest].quantity) {
            smallest = right;
        }

        if (smallest != index) {
            Product temp = heapArray[index];
            heapArray[index] = heapArray[smallest];
            heapArray[smallest] = temp;
            heapifyDown(smallest);
        }
    }

public:
    MinHeap(int initialCapacity = 50) {
        capacity = initialCapacity;
        heapSize = 0;
        heapArray = new Product[capacity];
    }

    ~MinHeap() {
        delete[] heapArray;
    }

    // ÈÖíİ ãäÊÌ ÌÏíÏ æÈÍØå İ ÇÎÑ ÇáãÕİæİÉ æÈŞÇÑä ÈÇááí ŞÈáå
    void insert(const Product& product) {
        if (heapSize == capacity) {
            resize();
        }
        heapArray[heapSize] = product;
        heapifyUp(heapSize);
        heapSize++;
    }

    // ÈÚÑÖ ÃŞá ãäÊÌ İí ÇáãÎÒæä ãä ÛíÑ ãÇ ÇãÓÍå Çæ åÑÌÚ ááŞãÉ
    Product peekMin() const {
        if (heapSize <= 0) {
            return Product();
        }
        return heapArray[0];
    }

    // ÇÓÊÎÑÇÌ æÍĞİ ÃŞá ãäÊÌ İí ÇáãÎÒæä æÈÚÏíä ääŞá ÇÎÑ ÚäÕÑ ááŞãÉ æääŞÕ ÇáÍÌã
    Product extractMin() {
        if (heapSize <= 0) {
            return Product();
        }
        if (heapSize == 1) {
            heapSize--;
            return heapArray[0];
        }

        Product root = heapArray[0];
        heapArray[0] = heapArray[heapSize - 1];
        heapSize--;
        heapifyDown(0);

        return root;
    }

    // ÈÍÏË ßãíÉ ãäÊÌ ãÚíä æÈÚíÏ ÊÑÊíÈå İ Çá Heap
    bool updateStock(const std::string& sku, int newQuantity) {
        for (int i = 0; i < heapSize; i++) {
            if (heapArray[i].sku == sku) {
                int oldQuantity = heapArray[i].quantity;
                heapArray[i].quantity = newQuantity;

                if (newQuantity < oldQuantity) {
                    heapifyUp(i);
                }
                else if (newQuantity > oldQuantity) {
                    heapifyDown(i);
                }
                return true;
            }
        }
        return false;
    }

    // ÈÔíá ãäÊÌ ÈÇá sku æÇÑÊÈ Çá heap ãä ÌÏíÏ
    bool removeBySku(const std::string& sku) {
        for (int i = 0; i < heapSize; i++) {
            if (heapArray[i].sku == sku) {
                heapArray[i] = heapArray[heapSize - 1];
                heapSize--;
                if (i < heapSize) {
                    heapifyDown(i);
                    heapifyUp(i);
                }
                return true;
            }
        }
        return false;
    }
    // ÈÌãÚ ßá ÇáãäÊÌÇÊ Çááí ßãíÊåÇ æÕáÊ áÍÏ ÇáÎØÑ İí ãÕİæİÉ æÇÑÌÚåÇ
    Product* getLowStockAlerts(int& outAlertCount) const {
        outAlertCount = 0;
        for (int i = 0; i < heapSize; i++) {
            if (heapArray[i].quantity <= heapArray[i].minThreshold) {
                outAlertCount++;
            }
        }

        if (outAlertCount == 0) {
            return nullptr;
        }

        Product* alerts = new Product[outAlertCount];
        int idx = 0;
        for (int i = 0; i < heapSize; i++) {
            if (heapArray[i].quantity <= heapArray[i].minThreshold) {
                alerts[idx++] = heapArray[i];
            }
        }
        return alerts;
    }

    int size() const {
        return heapSize;
    }

    bool isEmpty() const {
        return heapSize == 0;
    }
};
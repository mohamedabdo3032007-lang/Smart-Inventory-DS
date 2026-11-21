#pragma once
#include <string>
#include "models/Product.h"

class MinHeap {
private:
    Product* heapArray;
    int capacity;
    int heapSize;

    // ÏæÇá ÍÓÇÈ ãæÇŞÚ ÇáÃÈ æÇáÃÈäÇÁ İí ÇáãÕİæİÉ
    int parent(int i) const { return (i - 1) / 2; }
    int leftChild(int i) const { return (2 * i) + 1; }
    int rightChild(int i) const { return (2 * i) + 2; }

    // ãÖÇÚİÉ ÍÌã ÇáãÕİæİÉ ÇáÏíäÇãíßíÉ ÊáŞÇÆíÇğ ÚäÏ ÇáÇãÊáÇÁ (ÈÏíá std::vector)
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

    // ÅÚÇÏÉ ÊÑÊíÈ ÇáÚäÕÑ áÃÓİá ÈÚÏ ÇáÍĞİ Ãæ ÇáÊÚÏíá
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

    // Destructor áÊÍÑíÑ ÇáĞÇßÑÉ æãäÚ Memory Leaks
    ~MinHeap() {
        delete[] heapArray;
    }

    // ÅÖÇİÉ ãäÊÌ ÌÏíÏ ááÜ Heap - O(log n)
    void insert(const Product& product) {
        if (heapSize == capacity) {
            resize();
        }
        heapArray[heapSize] = product;
        heapifyUp(heapSize);
        heapSize++;
    }

    // ÚÑÖ ÃŞá ãäÊÌ İí ÇáãÎÒæä ÈÏæä ÍĞİå - O(1)
    Product peekMin() const {
        if (heapSize <= 0) {
            return Product();
        }
        return heapArray[0];
    }

    // ÇÓÊÎÑÇÌ æÍĞİ ÃŞá ãäÊÌ İí ÇáãÎÒæä - O(log n)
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

    // ÊÍÏíË ßãíÉ ãäÊÌ ãÚíä æÅÚÇÏÉ ÊÑÊíÈå İí ÇáÜ Heap - O(n) ááÈÍË + O(log n) ááÊÑÊíÈ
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

    // ÍĞİ ãäÊÌ äåÇÆíÇğ ãä ÇáÜ Heap ÈÇÓÊÎÏÇã ÇáÜ SKU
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
    // ÇÓÊÎÑÇÌ ßá ÇáãäÊÌÇÊ ÇáÊí æÕáÊ áÍÏ ÇáÎØÑ (quantity <= minThreshold) İí ãÕİæİÉ ÏíäÇãíßíÉ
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
#pragma once
#pragma once
#include <string>
#include <iostream>

// هيكل يمثل سجل العملية الواحدة في المخزن
struct Transaction {
    int id;
    std::string actionType; // "ADD", "REMOVE", "UPDATE_STOCK", "UPDATE_DETAILS", "UNDO", "REDO"
    std::string sku;
    std::string productName;
    int quantityChange;     // موجب للزيادة، سالب للنقصان، أو 0 للتعديل العام
    std::string details;

    Transaction() : id(0), quantityChange(0) {}

    Transaction(int transId, const std::string& type, const std::string& prodSku,
        const std::string& name, int qtyChange, const std::string& desc = "")
        : id(transId), actionType(type), sku(prodSku), productName(name),
        quantityChange(qtyChange), details(desc) {
    }
};

// عقدة القائمة المزدوجة اليدوية (Doubly Linked List Node)
struct DListNode {
    Transaction data;
    DListNode* prev;
    DListNode* next;

    DListNode(const Transaction& t) : data(t), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList {
private:
    DListNode* head;
    DListNode* tail;
    int listSize;
    int nextTransactionId;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), listSize(0), nextTransactionId(1) {}

    // Destructor لتحرير جميع العقد ومنع Memory Leaks
    ~DoublyLinkedList() {
        clear();
    }

    // إضافة عملية جديدة في نهاية السجل (الأحدث دائماً في النهاية) - O(1)
    void addTransaction(const std::string& actionType, const std::string& sku,
        const std::string& productName, int quantityChange,
        const std::string& details = "") {
        Transaction t(nextTransactionId++, actionType, sku, productName, quantityChange, details);
        DListNode* newNode = new DListNode(t);

        if (isEmpty()) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        listSize++;
    }

    // عرض السجل بالترتيب الزمني (من الأقدم للأحدث) - O(n)
    void printForward() const {
        if (isEmpty()) {
            std::cout << "No transactions recorded yet.\n";
            return;
        }

        DListNode* current = head;
        while (current != nullptr) {
            std::cout << "[#" << current->data.id << "] "
                << current->data.actionType << " | SKU: " << current->data.sku
                << " (" << current->data.productName << ") | Qty Change: "
                << current->data.quantityChange;
            if (!current->data.details.empty()) {
                std::cout << " | " << current->data.details;
            }
            std::cout << "\n";
            current = current->next;
        }
    }

    // عرض السجل عكسياً (من الأحدث للأقدم) باستخدام مؤشر prev - O(n)
    void printBackward() const {
        if (isEmpty()) {
            std::cout << "No transactions recorded yet.\n";
            return;
        }

        DListNode* current = tail;
        while (current != nullptr) {
            std::cout << "[#" << current->data.id << "] "
                << current->data.actionType << " | SKU: " << current->data.sku
                << " (" << current->data.productName << ") | Qty Change: "
                << current->data.quantityChange;
            if (!current->data.details.empty()) {
                std::cout << " | " << current->data.details;
            }
            std::cout << "\n";
            current = current->prev;
        }
    }

    // عرض آخر N عمليات فقط (مفيد لمعاينة أحدث النشاطات بسرعة)
    void printRecent(int count) const {
        if (isEmpty() || count <= 0) {
            std::cout << "No recent transactions.\n";
            return;
        }

        DListNode* current = tail;
        int printed = 0;
        while (current != nullptr && printed < count) {
            std::cout << "[#" << current->data.id << "] "
                << current->data.actionType << " | SKU: " << current->data.sku
                << " (" << current->data.productName << ") | Qty Change: "
                << current->data.quantityChange << "\n";
            current = current->prev;
            printed++;
        }
    }

    // استخراج كل السجلات في مصفوفة ديناميكية (مفيد للتصدير أو التقارير)
    Transaction* getAllTransactions(int& outCount) const {
        outCount = listSize;
        if (listSize == 0) {
            return nullptr;
        }

        Transaction* arr = new Transaction[listSize];
        DListNode* current = head;
        int idx = 0;

        while (current != nullptr) {
            arr[idx++] = current->data;
            current = current->next;
        }
        return arr;
    }

    int size() const {
        return listSize;
    }

    bool isEmpty() const {
        return listSize == 0;
    }

    void clear() {
        DListNode* current = head;
        while (current != nullptr) {
            DListNode* temp = current;
            current = current->next;
            delete temp;
        }
        head = tail = nullptr;
        listSize = 0;
    }
};
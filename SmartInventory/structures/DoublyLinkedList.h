#pragma once
#include <string>
#include <iostream>

using std::string;
using std::cout;

struct Transaction {
    int id;
    string actionType;
    string sku;
    string productName;
    int quantityChange;
    string details;

    Transaction() : id(0), quantityChange(0) {}

    Transaction(int transId, const string& type, const string& prodSku,
        const string& name, int qtyChange, const string& desc = "")
        : id(transId), actionType(type), sku(prodSku), productName(name),
        quantityChange(qtyChange), details(desc) {
    }
};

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

    // دالة داخلية لطباعة بيانات عقدة واحدة بدل تكرار الكود
    void printSingle(const DListNode* node) const {
        cout << "[#" << node->data.id << "] "
            << node->data.actionType << " | SKU: " << node->data.sku
            << " (" << node->data.productName << ") | Qty Change: "
            << node->data.quantityChange;
        if (!node->data.details.empty()) {
            cout << " | " << node->data.details;
        }
        cout << "\n";
    }

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), listSize(0), nextTransactionId(1) {}

    ~DoublyLinkedList() {
        clear();
    }

    // إضافة عملية جديدة في الآخر مباشرة باستخدام مؤشر tail - O(1)
    void addTransaction(const string& actionType, const string& sku,
        const string& productName, int quantityChange,
        const string& details = "") {

        Transaction tx(nextTransactionId++, actionType, sku, productName, quantityChange, details);
        DListNode* node = new DListNode(tx);

        if (isEmpty()) {
            head = tail = node;
        }
        else {
            // ربط العقدة الجديدة في الاتجاهين وتحديث الـ tail
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        listSize++;
    }

    // المرور من البداية للنهاية (الأقدم للأحدث)
    void printForward() const {
        if (isEmpty()) {
            cout << "No transactions recorded yet.\n";
            return;
        }

        DListNode* ptr = head;
        while (ptr != nullptr) {
            printSingle(ptr);
            ptr = ptr->next;
        }
    }

    // الرجوع من النهاية للبداية (الأحدث للأقدم)
    void printBackward() const {
        if (isEmpty()) {
            cout << "No transactions recorded yet.\n";
            return;
        }

        DListNode* ptr = tail;
        while (ptr != nullptr) {
            printSingle(ptr);
            ptr = ptr->prev;
        }
    }

    // طباعة آخر N عمليات فقط بدون المرور على باقي القائمة
    void printRecent(int count) const {
        if (isEmpty() || count <= 0) {
            cout << "No recent transactions.\n";
            return;
        }

        DListNode* ptr = tail;
        int counter = 0;
        while (ptr != nullptr && counter < count) {
            printSingle(ptr);
            ptr = ptr->prev;
            counter++;
        }
    }

    // حجز مصفوفة ديناميكية ونسخ السجلات فيها للتصدير
    Transaction* getAllTransactions(int& outCount) const {
        outCount = listSize;
        if (listSize == 0) return nullptr;

        Transaction* exportArr = new Transaction[listSize];
        DListNode* ptr = head;
        int index = 0;

        while (ptr != nullptr) {
            exportArr[index++] = ptr->data;
            ptr = ptr->next;
        }
        return exportArr;
    }

    int size() const { return listSize; }

    bool isEmpty() const { return listSize == 0; }

    // مسح كل العقد من الـ Heap لمنع تسريب الذاكرة (Memory Leak)
    void clear() {
        DListNode* ptr = head;
        while (ptr != nullptr) {
            DListNode* oldNode = ptr;
            ptr = ptr->next;
            delete oldNode;
        }
        head = tail = nullptr;
        listSize = 0;
    }
};
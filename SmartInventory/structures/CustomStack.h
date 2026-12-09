#pragma once
#include <string>
#include "../models/Product.h"

// (Redo) وا لإعادة (Undo) ميزة التراجع
enum class ActionType {
    ADD,
    REMOVE,
    UPDATE_STOCK,
    UPDATE_DETAILS
};


struct InventoryAction {
    ActionType type;        // ADD_PRODUCT, REMOVE_PRODUCT, UPDATE_PRODUCT
    Product previousState; // حالة المنتج قبل تنفيذ العملية
    Product newState;      // حالة المنتج بعد تنفيذ العملية

    InventoryAction() : type(ActionType::ADD) {}

    InventoryAction(ActionType t, const Product& prev, const Product& curr)
        : type(t), previousState(prev), newState(curr) {
    }
};


struct StackNode {
    InventoryAction action;
    StackNode* next;

    StackNode(const InventoryAction& act) : action(act), next(nullptr) {}
};

class CustomStack {
private:
    StackNode* topNode;
    int stackSize;

public:
    CustomStack() : topNode(nullptr), stackSize(0) {}

    
    ~CustomStack() {
        clear();
    }

    // إضافة عملية جديدة إلى قمة المكدس - O(1)
    void push(const InventoryAction& action) {
        StackNode* newNode = new StackNode(action);
        newNode->next = topNode;
        topNode = newNode;
        stackSize++;
    }

    // سحب وحذف آخر عملية من قمة المكدس - O(1)
    bool pop(InventoryAction& outAction) {
        if (isEmpty()) {
            return false;
        }
        StackNode* temp = topNode;
        outAction = topNode->action;
        topNode = topNode->next;
        delete temp;
        stackSize--;
        return true;
    }

    // الاطلاع على آخر عملية في القمة بدون حذفها - O(1)
    bool peek(InventoryAction& outAction) const {
        if (isEmpty()) {
            return false;
        }
        outAction = topNode->action;
        return true;
    }

    bool isEmpty() const {
        return topNode == nullptr;
    }

    int size() const {
        return stackSize;
    }

    // تفريغ المكدس بالكامل (مفيد لتصفير redoStack عند تنفيذ عملية جديدة)
    void clear() {
        while (topNode != nullptr) {
            StackNode* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
        stackSize = 0;
    }
};

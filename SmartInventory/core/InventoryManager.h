#pragma once
#include <iostream>
#include <string>
#include "../models/Product.h"
#include "../structures/HashTable.h"
#include "../structures/DoublyLinkedList.h"
#include "../structures/CustomStack.h"
#include "../MinHeap.h"
#include "MergeSort.h"
#include "FileManager.h"

using namespace std;

class InventoryManager {
private:
    HashTable productsTable;
    MinHeap stockHeap;
    DoublyLinkedList logs;
    CustomStack undoStack;
    CustomStack redoStack;

    void executeStackAction(const InventoryAction& act, bool isUndo) {
        Product target = isUndo ? act.previousState : act.newState;
        Product other = isUndo ? act.newState : act.previousState;

        if (act.type == ActionType::ADD) {
            if (isUndo) {
                productsTable.remove(other.sku);
                stockHeap.removeBySku(other.sku);
                logs.addTransaction("UNDO_ADD", other.sku, other.name, -other.quantity, "Cancelled add");
            }
            else {
                productsTable.insert(target);
                stockHeap.insert(target);
                logs.addTransaction("REDO_ADD", target.sku, target.name, target.quantity, "Re-added product");
            }
        }
        else if (act.type == ActionType::REMOVE) {
            if (isUndo) {
                productsTable.insert(target);
                stockHeap.insert(target);
                logs.addTransaction("UNDO_REMOVE", target.sku, target.name, target.quantity, "Restored product");
            }
            else {
                productsTable.remove(other.sku);
                stockHeap.removeBySku(other.sku);
                logs.addTransaction("REDO_REMOVE", other.sku, other.name, -other.quantity, "Deleted again");
            }
        }
        else {
            productsTable.insert(target);
            stockHeap.removeBySku(target.sku);
            stockHeap.insert(target);

            int diff = target.quantity - other.quantity;
            logs.addTransaction(isUndo ? "UNDO_EDIT" : "REDO_EDIT", target.sku, target.name, diff, "Updated from stack");
        }
    }

public:
    bool addProduct(const Product& p, bool saveToUndo = true) {
        if (productsTable.search(p.sku) != nullptr) {
            return false;
        }

        productsTable.insert(p);
        stockHeap.insert(p);
        logs.addTransaction("ADD", p.sku, p.name, p.quantity, p.category);

        if (saveToUndo) {
            undoStack.push(InventoryAction(ActionType::ADD, Product(), p));
            redoStack.clear();
        }
        return true;
    }

    Product* searchProduct(const string& sku) {
        return productsTable.search(sku);
    }

    bool updateStock(const string& sku, int newQty) {
        if (newQty < 0) return false;

        Product* p = productsTable.search(sku);
        if (p == nullptr) return false;

        Product oldProd = *p;
        int diff = newQty - oldProd.quantity;

        productsTable.updateQuantity(sku, newQty);
        stockHeap.updateStock(sku, newQty);

        Product newProd = *p;
        logs.addTransaction("STOCK_UPDATE", sku, newProd.name, diff,
            to_string(oldProd.quantity) + " -> " + to_string(newQty));

        undoStack.push(InventoryAction(ActionType::UPDATE_STOCK, oldProd, newProd));
        redoStack.clear();
        return true;
    }

    bool editProduct(const string& sku, const string& name, const string& cat, double price, int minT) {
        Product* p = productsTable.search(sku);
        if (p == nullptr) return false;

        Product oldProd = *p;
        Product newProd(sku, name, cat, price, p->quantity, minT);

        productsTable.insert(newProd);
        stockHeap.removeBySku(sku);
        stockHeap.insert(newProd);

        logs.addTransaction("EDIT", sku, name, 0, "Edited details");
        undoStack.push(InventoryAction(ActionType::UPDATE_DETAILS, oldProd, newProd));
        redoStack.clear();
        return true;
    }

    bool deleteProduct(const string& sku) {
        Product* p = productsTable.search(sku);
        if (p == nullptr) return false;

        Product backup = *p;
        productsTable.remove(sku);
        stockHeap.removeBySku(sku);

        logs.addTransaction("DELETE", backup.sku, backup.name, -backup.quantity, "Removed");
        undoStack.push(InventoryAction(ActionType::REMOVE, backup, Product()));
        redoStack.clear();
        return true;
    }

    bool undo() {
        InventoryAction act;
        if (!undoStack.pop(act)) return false;

        executeStackAction(act, true);
        redoStack.push(act);
        return true;
    }

    bool redo() {
        InventoryAction act;
        if (!redoStack.pop(act)) return false;

        executeStackAction(act, false);
        undoStack.push(act);
        return true;
    }

    void showAllProducts(int sortBy = 0, bool asc = true) const {
        int count = 0;
        Product* list = productsTable.getAllProducts(count);

        if (count == 0 || list == nullptr) {
            cout << "Inventory is empty.\n";
            return;
        }

        if (sortBy == 1) MergeSort::sortByPrice(list, count, asc);
        else if (sortBy == 2) MergeSort::sortByQuantity(list, count, asc);
        else if (sortBy == 3) MergeSort::sortByName(list, count, asc);

        cout << "\n--- Products (" << count << ") ---\n";
        for (int i = 0; i < count; i++) {
            cout << list[i].sku << " | "
                << list[i].name << " (" << list[i].category << ") | "
                << "Price: " << list[i].price << " | "
                << "Qty: " << list[i].quantity;

            if (list[i].quantity <= list[i].minThreshold) {
                cout << " [LOW STOCK]";
            }
            cout << "\n";
        }

        delete[] list;
    }

    void showLowStock() const {
        if (!stockHeap.isEmpty()) {
            Product minItem = stockHeap.peekMin();
            cout << "\nLowest item right now: " << minItem.name
                << " (" << minItem.sku << ") -> Qty: " << minItem.quantity << "\n";
        }

        int alertCount = 0;
        Product* alerts = stockHeap.getLowStockAlerts(alertCount);

        if (alertCount == 0 || alerts == nullptr) {
            cout << "No low stock alerts.\n";
            return;
        }

        cout << "Items below threshold (" << alertCount << "):\n";
        for (int i = 0; i < alertCount; i++) {
            cout << "- " << alerts[i].sku << " | " << alerts[i].name
                << " | Qty: " << alerts[i].quantity
                << " (Min: " << alerts[i].minThreshold << ")\n";
        }
        delete[] alerts;
    }

    void showHistory(int mode, int limit = 5) const {
        cout << "\n--- History ---\n";
        if (mode == 1) logs.printForward();
        else if (mode == 2) logs.printBackward();
        else logs.printRecent(limit);
    }

    bool saveCSV(const string& file) const {
        int count = 0;
        Product* arr = productsTable.getAllProducts(count);
        bool ok = FileManager::saveToCSV(file, arr, count);
        delete[] arr;
        return ok;
    }

    bool loadCSV(const string& file) {
        Product* arr = nullptr;
        int count = 0;
        if (!FileManager::loadFromCSV(file, arr, count)) return false;

        if (count > 0 && arr != nullptr) {
            productsTable.clear();
            while (!stockHeap.isEmpty()) stockHeap.extractMin();
            undoStack.clear();
            redoStack.clear();

            for (int i = 0; i < count; i++) {
                productsTable.insert(arr[i]);
                stockHeap.insert(arr[i]);
            }
            logs.addTransaction("LOAD_CSV", "ALL", "File Import", count, file);
            delete[] arr;
        }
        return true;
    }

    void initDemoData() {
        addProduct(Product("SKU-101", "Dell Laptop", "Electronics", 42500, 12, 5), false);
        addProduct(Product("SKU-102", "Wireless Mouse", "Accessories", 450, 3, 10), false);
        addProduct(Product("SKU-103", "Mechanical Keyboard", "Accessories", 1850, 8, 5), false);
        addProduct(Product("SKU-104", "USB-C Hub", "Adapters", 950, 2, 8), false);
        addProduct(Product("SKU-105", "IPS Monitor 27", "Monitors", 8900, 6, 4), false);
    }
};

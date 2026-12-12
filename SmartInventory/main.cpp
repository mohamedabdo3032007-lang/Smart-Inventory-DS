#include <iostream>
#include <string>
#include "core/InventoryManager.h"

using namespace std;

int main() {
    InventoryManager inv;
    inv.initDemoData();

    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Smart Inventory System ===\n"
            << "1. Add Product\n"
            << "2. Search by SKU\n"
            << "3. Update Quantity\n"
            << "4. Edit Product Info\n"
            << "5. Delete Product\n"
            << "6. Show All Products\n"
            << "7. Low Stock Alerts\n"
            << "8. Transaction History\n"
            << "9. Undo\n"
            << "10. Redo\n"
            << "11. Save to CSV\n"
            << "12. Load from CSV\n"
            << "0. Exit\n"
            << "Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid number.\n";
            continue;
        }
        cin.ignore();

        switch (choice) {
        case 1: {
            string sku, name, cat;
            double price;
            int qty, minT;

            cout << "SKU: "; getline(cin, sku);
            cout << "Name: "; getline(cin, name);
            cout << "Category: "; getline(cin, cat);
            cout << "Price: "; cin >> price;
            cout << "Quantity: "; cin >> qty;
            cout << "Min Threshold: "; cin >> minT;
            cin.ignore();

            if (inv.addProduct(Product(sku, name, cat, price, qty, minT)))
                cout << "Added.\n";
            else
                cout << "SKU already exists!\n";
            break;
        }
        case 2: {
            string sku;
            cout << "Enter SKU: "; getline(cin, sku);
            Product* p = inv.searchProduct(sku);
            if (p != nullptr) {
                cout << "Found -> " << p->name << " | Cat: " << p->category
                    << " | Price: " << p->price << " | Qty: " << p->quantity << "\n";
            }
            else {
                cout << "Not found.\n";
            }
            break;
        }
        case 3: {
            string sku;
            int qty;
            cout << "SKU: "; getline(cin, sku);
            cout << "New Quantity: "; cin >> qty;
            cin.ignore();

            if (inv.updateStock(sku, qty)) cout << "Updated.\n";
            else cout << "Failed (check SKU or quantity).\n";
            break;
        }
        case 4: {
            string sku, name, cat;
            double price;
            int minT;

            cout << "SKU to edit: "; getline(cin, sku);
            if (inv.searchProduct(sku) == nullptr) {
                cout << "Product not found.\n";
                break;
            }
            cout << "New Name: "; getline(cin, name);
            cout << "New Category: "; getline(cin, cat);
            cout << "New Price: "; cin >> price;
            cout << "New Min Threshold: "; cin >> minT;
            cin.ignore();

            if (inv.editProduct(sku, name, cat, price, minT)) cout << "Saved.\n";
            break;
        }
        case 5: {
            string sku;
            cout << "SKU to delete: "; getline(cin, sku);
            if (inv.deleteProduct(sku)) cout << "Deleted.\n";
            else cout << "Not found.\n";
            break;
        }
        case 6: {
            int s = 0, dir = 1;
            cout << "Sort by (0: None, 1: Price, 2: Qty, 3: Name): ";
            cin >> s;
            bool asc = true;
            if (s >= 1 && s <= 3) {
                cout << "Order (1: Asc, 2: Desc): ";
                cin >> dir;
                asc = (dir != 2);
            }
            cin.ignore();
            inv.showAllProducts(s, asc);
            break;
        }
        case 7:
            inv.showLowStock();
            break;

        case 8: {
            int m = 1, n = 5;
            cout << "View (1: Oldest first, 2: Newest first, 3: Recent N): ";
            cin >> m;
            if (m == 3) {
                cout << "Count: ";
                cin >> n;
            }
            cin.ignore();
            inv.showHistory(m, n);
            break;
        }
        case 9:
            if (inv.undo()) cout << "Undo done.\n";
            else cout << "Nothing to undo.\n";
            break;

        case 10:
            if (inv.redo()) cout << "Redo done.\n";
            else cout << "Nothing to redo.\n";
            break;

        case 11: {
            string fname;
            cout << "Filename (e.g. data.csv): "; getline(cin, fname);
            if (inv.saveCSV(fname)) cout << "Saved to " << fname << "\n";
            else cout << "Error saving file.\n";
            break;
        }
        case 12: {
            string fname;
            cout << "Filename (e.g. data.csv): "; getline(cin, fname);
            if (inv.loadCSV(fname)) cout << "Loaded from " << fname << "\n";
            else cout << "Error opening file.\n";
            break;
        }
        case 0:
            cout << "Bye.\n";
            break;

        default:
            cout << "Wrong choice.\n";
        }
    }

    return 0;
}

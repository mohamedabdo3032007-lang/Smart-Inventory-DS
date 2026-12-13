#define _CRT_SECURE_NO_WARNINGS
#include "httplib.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <mutex>
#include <thread>
#include <chrono>
#include "core/InventoryManager.h"

using namespace std;

string jsonEscape(const string& s) {
    string out;
    out.reserve(s.size() + 8);
    for (char c : s) {
        switch (c) {
        case '"':  out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\b': out += "\\b";  break;
        case '\f': out += "\\f";  break;
        case '\n': out += "\\n";  break;
        case '\r': out += "\\r";  break;
        case '\t': out += "\\t";  break;
        default:   out += c;      break;
        }
    }
    return out;
}

string productToJson(const Product& p) {
    ostringstream oss;
    oss << "{"
        << "\"sku\":\"" << jsonEscape(p.sku) << "\","
        << "\"name\":\"" << jsonEscape(p.name) << "\","
        << "\"category\":\"" << jsonEscape(p.category) << "\","
        << "\"price\":" << p.price << ","
        << "\"quantity\":" << p.quantity << ","
        << "\"minThreshold\":" << p.minThreshold
        << "}";
    return oss.str();
}

template <typename Func>
string captureCout(Func fn) {
    ostringstream buffer;
    streambuf* oldBuf = cout.rdbuf(buffer.rdbuf());
    fn();
    cout.rdbuf(oldBuf);
    return buffer.str();
}

string readHtmlFile() {
    const char* paths[] = { "index.html", "../../index.html", "../index.html" };
    for (const char* path : paths) {
        ifstream file(path);
        if (file.is_open()) {
            ostringstream ss;
            ss << file.rdbuf();
            return ss.str();
        }
    }
    return "<h2>index.html not found! Make sure index.html is next to main.cpp.</h2>";
}

int main() {
    InventoryManager inv;
    inv.initDemoData();
    mutex mtx;

    httplib::Server svr;

    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(readHtmlFile(), "text/html; charset=UTF-8");
        });

    svr.Get("/api/products", [&](const httplib::Request& req, httplib::Response& res) {
        lock_guard<mutex> lock(mtx);
        int sortOpt = 0;
        if (req.has_param("sort")) {
            try { sortOpt = stoi(req.get_param_value("sort")); }
            catch (...) { sortOpt = 0; }
        }

        int sortBy = 0;
        bool asc = true;
        if (sortOpt == 1) { sortBy = 1; asc = true; }
        else if (sortOpt == 2) { sortBy = 1; asc = false; }
        else if (sortOpt == 3) { sortBy = 2; asc = true; }
        else if (sortOpt == 4) { sortBy = 2; asc = false; }
        else if (sortOpt == 5) { sortBy = 3; asc = true; }
        else if (sortOpt == 6) { sortBy = 3; asc = false; }

        string output = captureCout([&]() {
            inv.showAllProducts(sortBy, asc);
            });

        vector<string> items;
        istringstream iss(output);
        string line;
        while (getline(iss, line)) {
            size_t pos = line.find(" | ");
            if (pos != string::npos) {
                string sku = line.substr(0, pos);
                Product* p = inv.searchProduct(sku);
                if (p != nullptr) {
                    items.push_back(productToJson(*p));
                }
            }
        }

        ostringstream json;
        json << "{\"products\":[";
        for (size_t i = 0; i < items.size(); i++) {
            if (i > 0) json << ",";
            json << items[i];
        }
        json << "]}";
        res.set_content(json.str(), "application/json; charset=UTF-8");
        });

    svr.Get("/api/search", [&](const httplib::Request& req, httplib::Response& res) {
        lock_guard<mutex> lock(mtx);
        string sku = req.has_param("sku") ? req.get_param_value("sku") : "";
        Product* p = inv.searchProduct(sku);
        if (p != nullptr) {
            res.set_content("{\"found\":true,\"product\":" + productToJson(*p) + "}", "application/json; charset=UTF-8");
        }
        else {
            res.set_content("{\"found\":false}", "application/json; charset=UTF-8");
        }
        });

    svr.Get("/api/alerts", [&](const httplib::Request&, httplib::Response& res) {
        lock_guard<mutex> lock(mtx);
        string output = captureCout([&]() {
            inv.showLowStock();
            });

        string lowestJson = "null";
        vector<string> alerts;
        istringstream iss(output);
        string line;

        while (getline(iss, line)) {
            size_t arrowPos = line.find(") -> Qty:");
            if (line.rfind("Lowest item right now:", 0) == 0 && arrowPos != string::npos) {
                size_t openParen = line.rfind('(', arrowPos);
                if (openParen != string::npos) {
                    string lowSku = line.substr(openParen + 1, arrowPos - openParen - 1);
                    Product* lp = inv.searchProduct(lowSku);
                    if (lp != nullptr) lowestJson = productToJson(*lp);
                }
            }
            else if (line.rfind("- ", 0) == 0) {
                size_t sep = line.find(" | ", 2);
                if (sep != string::npos) {
                    string alertSku = line.substr(2, sep - 2);
                    Product* ap = inv.searchProduct(alertSku);
                    if (ap != nullptr) alerts.push_back(productToJson(*ap));
                }
            }
        }

        ostringstream json;
        json << "{\"lowest\":" << lowestJson << ",\"alerts\":[";
        for (size_t i = 0; i < alerts.size(); i++) {
            if (i > 0) json << ",";
            json << alerts[i];
        }
        json << "]}";
        res.set_content(json.str(), "application/json; charset=UTF-8");
        });

    svr.Get("/api/history", [&](const httplib::Request& req, httplib::Response& res) {
        lock_guard<mutex> lock(mtx);
        int mode = 3;
        if (req.has_param("mode")) {
            try { mode = stoi(req.get_param_value("mode")); }
            catch (...) { mode = 3; }
        }
        string logText = captureCout([&]() {
            inv.showHistory(mode, 15);
            });
        res.set_content("{\"log\":\"" + jsonEscape(logText) + "\"}", "application/json; charset=UTF-8");
        });

    svr.Post("/api/add", [&](const httplib::Request& req, httplib::Response& res) {
        lock_guard<mutex> lock(mtx);
        try {
            string sku = req.get_param_value("sku");
            string name = req.get_param_value("name");
            string cat = req.get_param_value("category");
            double price = stod(req.get_param_value("price"));
            int qty = stoi(req.get_param_value("quantity"));
            int minT = stoi(req.get_param_value("minThreshold"));

            if (sku.empty() || name.empty()) {
                res.set_content("{\"ok\":false,\"message\":\"SKU and Name are required\"}", "application/json");
                return;
            }
            bool ok = inv.addProduct(Product(sku, name, cat, price, qty, minT));
            string msg = ok
                ? "HashTable::insert(\"" + sku + "\") O(1) + MinHeap::insert() O(log n)"
                : "Duplicate SKU rejected by HashTable::search() in O(1)";
            res.set_content(string("{\"ok\":") + (ok ? "true" : "false") + ",\"message\":\"" + jsonEscape(msg) + "\"}", "application/json");
        }
        catch (...) {
            res.set_content("{\"ok\":false,\"message\":\"Invalid numeric input\"}", "application/json");
        }
        });

    svr.Post("/api/stock", [&](const httplib::Request& req, httplib::Response& res) {
        lock_guard<mutex> lock(mtx);
        try {
            string sku = req.get_param_value("sku");
            int qty = stoi(req.get_param_value("quantity"));
            bool ok = inv.updateStock(sku, qty);
            string msg = ok
                ? "HashTable::updateQuantity() O(1) + MinHeap::updateStock() O(log n)"
                : "Failed to update stock";
            res.set_content(string("{\"ok\":") + (ok ? "true" : "false") + ",\"message\":\"" + jsonEscape(msg) + "\"}", "application/json");
        }
        catch (...) {
            res.set_content("{\"ok\":false,\"message\":\"Invalid quantity\"}", "application/json");
        }
        });

    svr.Post("/api/edit", [&](const httplib::Request& req, httplib::Response& res) {
        lock_guard<mutex> lock(mtx);
        try {
            string sku = req.get_param_value("sku");
            string name = req.get_param_value("name");
            string cat = req.get_param_value("category");
            double price = stod(req.get_param_value("price"));
            int minT = stoi(req.get_param_value("minThreshold"));

            bool ok = inv.editProduct(sku, name, cat, price, minT);
            string msg = ok
                ? "Product updated in HashTable + MinHeap & pushed to undoStack O(1)"
                : "Edit failed";
            res.set_content(string("{\"ok\":") + (ok ? "true" : "false") + ",\"message\":\"" + jsonEscape(msg) + "\"}", "application/json");
        }
        catch (...) {
            res.set_content("{\"ok\":false,\"message\":\"Invalid input values\"}", "application/json");
        }
        });

    svr.Post("/api/delete", [&](const httplib::Request& req, httplib::Response& res) {
        lock_guard<mutex> lock(mtx);
        string sku = req.get_param_value("sku");
        bool ok = inv.deleteProduct(sku);
        string msg = ok
            ? "HashTable::remove(\"" + sku + "\") O(1) + MinHeap::removeBySku() + undoStack::push()"
            : "Delete failed";
        res.set_content(string("{\"ok\":") + (ok ? "true" : "false") + ",\"message\":\"" + jsonEscape(msg) + "\"}", "application/json");
        });

    svr.Post("/api/undo", [&](const httplib::Request&, httplib::Response& res) {
        lock_guard<mutex> lock(mtx);
        bool ok = inv.undo();
        string msg = ok
            ? "CustomStack::pop(undoStack) -> Reverted state & pushed to redoStack in O(1)"
            : "Nothing left in undoStack";
        res.set_content(string("{\"ok\":") + (ok ? "true" : "false") + ",\"message\":\"" + jsonEscape(msg) + "\"}", "application/json");
        });

    svr.Post("/api/redo", [&](const httplib::Request&, httplib::Response& res) {
        lock_guard<mutex> lock(mtx);
        bool ok = inv.redo();
        string msg = ok
            ? "CustomStack::pop(redoStack) -> Re-applied state & pushed to undoStack in O(1)"
            : "Nothing left in redoStack";
        res.set_content(string("{\"ok\":") + (ok ? "true" : "false") + ",\"message\":\"" + jsonEscape(msg) + "\"}", "application/json");
        });

    svr.Post("/api/save", [&](const httplib::Request&, httplib::Response& res) {
        lock_guard<mutex> lock(mtx);
        bool ok = inv.saveCSV("inventory_data.csv");
        string msg = ok ? "FileManager::saveToCSV(\"inventory_data.csv\") — Exported successfully" : "CSV Save failed";
        res.set_content(string("{\"ok\":") + (ok ? "true" : "false") + ",\"message\":\"" + jsonEscape(msg) + "\"}", "application/json");
        });

    svr.Post("/api/load", [&](const httplib::Request&, httplib::Response& res) {
        lock_guard<mutex> lock(mtx);
        bool ok = inv.loadCSV("inventory_data.csv");
        string msg = ok ? "FileManager::loadFromCSV(\"inventory_data.csv\") — Rebuilt HashTable & MinHeap" : "CSV file not found (Save CSV first)";
        res.set_content(string("{\"ok\":") + (ok ? "true" : "false") + ",\"message\":\"" + jsonEscape(msg) + "\"}", "application/json");
        });

    cout << "====================================================\n";
    cout << " Smart Inventory Dashboard running on:\n";
    cout << " http://localhost:8080\n";
    cout << "====================================================\n";

    thread([]() {
        this_thread::sleep_for(chrono::milliseconds(450));
        system("start http://localhost:8080");
        }).detach();

    svr.listen("0.0.0.0", 8080);
    return 0;
}

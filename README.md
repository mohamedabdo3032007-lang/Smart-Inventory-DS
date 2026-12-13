# Smart Inventory Management System (C++)

A console-based **Smart Inventory Management System** built from scratch in C++ without relying on STL containers (`std::map`, `std::list`, `std::stack`, or `std::priority_queue`). Every core data structure and sorting algorithm is custom-implemented to achieve optimal runtime performance and manual memory safety.

---

## Key Features

- **Fast Product Lookup (`O(1)` average):** Search, insert, and delete products instantly using unique SKUs.
- **Automated Low-Stock Monitoring:** Tracks products with the lowest stock at the root of a binary Min-Heap and flags items at or below their minimum threshold.
- **Full Undo / Redo Engine:** Reverts or re-applies additions, deletions, stock updates, and detail edits while keeping all underlying structures synchronized.
- **Bidirectional Transaction Audit Log:** Records every inventory movement and supports forward (oldest-to-newest), backward (newest-to-oldest), and recent-N traversal.
- **Multi-Criteria Sorting:** Sorts inventory items ascending or descending by **Price**, **Quantity**, or **Name** using Merge Sort.
- **CSV File Persistence:** Exports current inventory state to `.csv` files and reloads datasets cleanly into memory.

---

## Data Structures & Algorithms

| Component | File Location | Role in System |
| :--- | :--- | :--- |
| **Hash Table** (Separate Chaining) | `structures/HashTable.h` | Primary SKU-indexed product storage for fast lookup, insertion, and removal. |
| **Binary Min-Heap** | `MinHeap.h` | Prioritizes lowest-quantity products at index `[0]` for instant low-stock alerts. |
| **Doubly Linked List** | `structures/DoublyLinkedList.h` | Maintains chronological transaction logs with `head` and `tail` pointers. |
| **Dual Custom Stacks** (`undoStack` & `redoStack`) | `structures/CustomStack.h` | Stores action snapshots (`previousState` & `newState`) for LIFO Undo/Redo. |
| **Merge Sort** | `core/MergeSort.h` | Divide-and-conquer sorting by price, quantity, or product name. |
| **CSV File Manager** | `core/FileManager.h` | Handles file serialization (`saveToCSV`) and parsing (`loadFromCSV`). |

---

## Time Complexity Overview

*Note: $n$ represents the total number of products in the inventory, and $k$ represents the number of items below their stock threshold.*

| Operation | Data Structure / Algorithm | Average Time | Worst-Case Time |
| :--- | :--- | :---: | :---: |
| Search / Insert / Delete by SKU | Hash Table | $O(1)$ | $O(n)$ |
| Peek Lowest-Stock Product | Min-Heap | $O(1)$ | $O(1)$ |
| Update Product Stock in Heap | Min-Heap | $O(\log n)$ | $O(\log n)$ |
| Collect All Low-Stock Alerts | Min-Heap | $O(n)$ | $O(n)$ |
| Record New Transaction | Doubly Linked List | $O(1)$ | $O(1)$ |
| Undo / Redo Last Action | Custom Stack | $O(1)$ | $O(1)$ |
| Sort All Products | Merge Sort | $O(n \log n)$ | $O(n \log n)$ |

---

## Project Structure

```text
Smart-Inventory-DS/
├── models/
│   └── Product.h               # Core Product entity struct
├── structures/
│   ├── HashTable.h             # Custom Hash Table with separate chaining
│   ├── DoublyLinkedList.h      # Bidirectional transaction log
│   └── CustomStack.h           # LIFO stack for Undo/Redo snapshots
├── core/
│   ├── InventoryManager.h      # Central orchestrator syncing all structures
│   ├── MergeSort.h             # Divide-and-conquer sorting utility
│   └── FileManager.h           # CSV export and import handler
├── MinHeap.h                   # Dynamic array-based Min-Heap
├── main.cpp                    # Interactive 12-option CLI menu
├── Smart_Inventory_Report.pdf  # Full technical documentation
└── Smart_Inventory_Presentation.pptx
```

---

## How to Build & Run

### Option 1: Visual Studio (Windows)
1. Open `SmartInventory.sln` (or `SmartInventory.vcxproj`) in **Visual Studio**.
2. Set the build configuration to `Debug` or `Release` (`x64`).
3. Press **`Ctrl + F5`** to build and launch the console application (preloaded with demo inventory items).

### Option 2: G++ Compiler (CLI)
```bash
g++ -std=c++17 main.cpp -o SmartInventory
./SmartInventory
```

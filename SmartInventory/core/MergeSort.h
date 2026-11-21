#pragma once
#pragma once
#include "../models/Product.h"

enum class SortCriteria {
    PRICE,
    QUANTITY,
    NAME
};
class MergeSort {
private:
 
    static bool compare(const Product& a, const Product& b, SortCriteria criteria, bool ascending) {
        if (criteria == SortCriteria::PRICE) {
            return ascending ? (a.price <= b.price) : (a.price >= b.price);
        }
        else if (criteria == SortCriteria::QUANTITY) {
            return ascending ? (a.quantity <= b.quantity) : (a.quantity >= b.quantity);
        }
        else { 
            return ascending ? (a.name <= b.name) : (a.name >= b.name);
        }
    }
    static void merge(Product* arr, int left, int mid, int right, SortCriteria criteria, bool ascending) {
        int n1 = mid - left + 1;
        int n2 = right - mid;

        Product* leftArr = new Product[n1];
        Product* rightArr = new Product[n2];

        for (int i = 0; i < n1; i++)
            leftArr[i] = arr[left + i];
        for (int j = 0; j < n2; j++)
            rightArr[j] = arr[mid + 1 + j];

        int i = 0;      
        int j = 0;      
        int k = left;   
        while (i < n1 && j < n2) {
            if (compare(leftArr[i], rightArr[j], criteria, ascending)) {
                arr[k] = leftArr[i];
                i++;
            }
            else {
                arr[k] = rightArr[j];
                j++;
            }
            k++;
        }
        while (i < n1) {
            arr[k] = leftArr[i];
            i++;
            k++;
        }
        while (j < n2) {
            arr[k] = rightArr[j];
            j++;
            k++;
        }
        delete[] leftArr;
        delete[] rightArr;
    }
    static void mergeSortRecursive(Product* arr, int left, int right, SortCriteria criteria, bool ascending) {
        if (left >= right) {
            return;
        }
        int mid = left + (right - left) / 2;
        mergeSortRecursive(arr, left, mid, criteria, ascending);
        mergeSortRecursive(arr, mid + 1, right, criteria, ascending);
        merge(arr, left, mid, right, criteria, ascending);
    }
public:
    static void sortByPrice(Product* arr, int count, bool ascending = true) {
        if (arr == nullptr || count <= 1) return;
        mergeSortRecursive(arr, 0, count - 1, SortCriteria::PRICE, ascending);
    }
    static void sortByQuantity(Product* arr, int count, bool ascending = true) {
        if (arr == nullptr || count <= 1) return;
        mergeSortRecursive(arr, 0, count - 1, SortCriteria::QUANTITY, ascending);
    }
    static void sortByName(Product* arr, int count, bool ascending = true) {
        if (arr == nullptr || count <= 1) return;
        mergeSortRecursive(arr, 0, count - 1, SortCriteria::NAME, ascending);
    }
};
#pragma once
#include "../models/Product.h"
using namespace std;

enum class SortCriteria {
    PRICE,
    QUANTITY,
    NAME
};

class MergeSort {
private:

    static bool compare(const Product& a, const Product& b,
        SortCriteria criteria, bool ascending) {
        if (criteria == SortCriteria::PRICE) {
            return ascending ? (a.price <= b.price) : (a.price >= b.price);
		}// Compare by quantity
        else if (criteria == SortCriteria::QUANTITY) {
            return ascending ? (a.quantity <= b.quantity) : (a.quantity >= b.quantity);
		}// Compare by name
		else { 
			return ascending ? (a.name <= b.name) : (a.name >= b.name);
		}

    }

    static void merge(Product* arr, int left, int mid, int right,
        SortCriteria criteria, bool ascending) {
        int leftSize = mid - left + 1;
        int rightSize = right - mid;

        Product* leftArr = new Product[leftSize];
        Product* rightArr = new Product[rightSize];

        for (int i = 0; i < leftSize; i++)
            leftArr[i] = arr[left + i];
        for (int j = 0; j < rightSize; j++)
            rightArr[j] = arr[mid + 1 + j];

        int i = 0;
        int j = 0;
        int k = left;

        while (i < leftSize && j < rightSize) {
            if (compare(leftArr[i], rightArr[j], criteria, ascending))
                arr[k++] = leftArr[i++];
            else
                arr[k++] = rightArr[j++];
        }

        
        while (i < leftSize)
            arr[k++] = leftArr[i++];
        while (j < rightSize)
            arr[k++] = rightArr[j++];

        delete[] leftArr;
        delete[] rightArr;
    }

    static void mergeSort(Product* arr, int left, int right,
        SortCriteria criteria, bool ascending) {
        if (left >= right) return;

        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid, criteria, ascending);
        mergeSort(arr, mid + 1, right, criteria, ascending);
        merge(arr, left, mid, right, criteria, ascending);
    }

public:
    static void sortByPrice(Product* arr, int count, bool ascending = true) {
        if (arr == nullptr || count <= 1) return;
        mergeSort(arr, 0, count - 1, SortCriteria::PRICE, ascending);
    }

    static void sortByQuantity(Product* arr, int count, bool ascending = true) {
        if (arr == nullptr || count <= 1) return;
        mergeSort(arr, 0, count - 1, SortCriteria::QUANTITY, ascending);
    }

    static void sortByName(Product* arr, int count, bool ascending = true) {
        if (arr == nullptr || count <= 1) return;
        mergeSort(arr, 0, count - 1, SortCriteria::NAME, ascending);
    }
};
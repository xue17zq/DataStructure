#include <iostream>

#include "QuickSort.h"

void printArray(const int a[], int n) {
    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            std::cout << ' ';
        }
        std::cout << a[i];
    }
    std::cout << '\n';
}

void runCase(const char* title, int a[], int n) {
    std::cout << title << " 排序前：";
    printArray(a, n);
    quickSort(a, 0, n - 1);
    std::cout << title << " 排序后：";
    printArray(a, n);
}

int main() {
    int a1[] = {49, 38, 65, 97, 76, 13, 27, 49};
    int a2[] = {9, 7, 5, 3, 1};
    int a3[] = {5, 2, 8, 2, 5, 1};

    runCase("用例1", a1, 8);
    runCase("用例2", a2, 5);
    runCase("用例3", a3, 6);
    return 0;
}

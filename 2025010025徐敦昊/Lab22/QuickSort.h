#ifndef QUICKSORT_H
#define QUICKSORT_H

// 一趟划分：以 a[low] 为枢轴，将区间 a[low..high] 划分为左 <= 枢轴、右 >= 枢轴，
// 返回枢轴最终所在下标。
int partition(int a[], int low, int high) {
    int pivot = a[low];
    int i = low;
    for (int j = low + 1; j <= high; ++j) {
        if (a[j] <= pivot) {
            ++i;
            int temp = a[i];
            a[i] = a[j];
            a[j] = temp;
        }
    }
    int temp = a[low];
    a[low] = a[i];
    a[i] = temp;
    return i;
}

// 快速排序：对区间 a[low..high] 进行升序排序。
void quickSort(int a[], int low, int high) {
    if (low >= high) {
        return;
    }
    int pivotIndex = partition(a, low, high);
    quickSort(a, low, pivotIndex - 1);
    quickSort(a, pivotIndex + 1, high);
}

#endif

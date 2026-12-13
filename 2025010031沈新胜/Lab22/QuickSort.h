#ifndef QUICKSORT_H
#define QUICKSORT_H

// 一趟划分：以 a[low] 为枢轴，将区间 a[low..high] 划分为左 <= 枢轴、右 >= 枢轴，
// 返回枢轴最终所在下标。
int partition(int a[], int low, int high) {
    int pivot = a[low];
    int i = low;
    int j = high;

    while (i < j) {
        while (i < j && a[j] >= pivot) {
            --j;
        }
        a[i] = a[j];

        while (i < j && a[i] <= pivot) {
            ++i;
        }
        a[j] = a[i];
    }

    a[i] = pivot;
    return i;
}

// 快速排序：对区间 a[low..high] 进行升序排序。
void quickSort(int a[], int low, int high) {
    if (low < high) {
        int pivotPos = partition(a, low, high);
        quickSort(a, low, pivotPos - 1);
        quickSort(a, pivotPos + 1, high);
    }
}

#endif

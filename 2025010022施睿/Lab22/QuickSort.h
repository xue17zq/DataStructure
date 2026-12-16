#ifndef QUICKSORT_H
#define QUICKSORT_H

// 一趟划分：以 a[low] 为枢轴，将区间 a[low..high] 划分为左 <= 枢轴、右 >= 枢轴，
// 返回枢轴最终所在下标。
int partition(int a[], int low, int high) {
    int pivot = a[low];          // 暂存枢轴，a[low] 空出一个“坑”
    while (low < high) {
        while (low < high && a[high] >= pivot) {
            --high;              // 从右端找第一个小于枢轴的元素
        }
        a[low] = a[high];        // 填到左边的坑里
        while (low < high && a[low] <= pivot) {
            ++low;               // 从左端找第一个大于枢轴的元素
        }
        a[high] = a[low];        // 填到右边的坑里
    }
    a[low] = pivot;              // 枢轴归位
    return low;
}

// 快速排序：对区间 a[low..high] 进行升序排序。
void quickSort(int a[], int low, int high) {
    if (low < high) {
        int pivotPos = partition(a, low, high);
        quickSort(a, low, pivotPos - 1);    // 递归排左子区间
        quickSort(a, pivotPos + 1, high);   // 递归排右子区间
    }
}

#endif
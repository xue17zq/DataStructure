#ifndef QUICKSORT_H
#define QUICKSORT_H

// 一趟划分：以 a[low] 为枢轴，将区间 a[low..high] 划分为左 <= 枢轴、右 >= 枢轴，
// 返回枢轴最终所在下标。
int partition(int a[], int low, int high) {
    int pivot = a[low];
    while (low < high) {
        // 从右向左找第一个小于 pivot 的元素，放到左空位
        while (low < high && a[high] >= pivot) {
            --high;
        }
        a[low] = a[high];
        // 从左向右找第一个大于 pivot 的元素，放到右空位
        while (low < high && a[low] <= pivot) {
            ++low;
        }
        a[high] = a[low];
    }
    // low == high，枢轴归位
    a[low] = pivot;
    return low;
}

// 快速排序：对区间 a[low..high] 进行升序排序。
void quickSort(int a[], int low, int high) {
    if (low < high) {
        int pos = partition(a, low, high);
        quickSort(a, low, pos - 1);
        quickSort(a, pos + 1, high);
    }
}

#endif

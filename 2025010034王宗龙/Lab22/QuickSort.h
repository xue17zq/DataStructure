#ifndef QUICKSORT_H
#define QUICKSORT_H

// 一趟划分：以 a[low] 为枢轴，将区间 a[low..high] 划分为左 <= 枢轴、右 >= 枢轴，
// 返回枢轴最终所在下标。
int partition(int a[], int low, int high) {
    int pivot = a[low];                 // 枢轴：取区间左端 a[low]
    while (low < high) {
        // 从右向左扫描，找第一个小于枢轴的元素
        while (low < high && a[high] >= pivot) {
            --high;
        }
        a[low] = a[high];               // 移到左侧，low 处空出
        // 从左向右扫描，找第一个大于枢轴的元素
        while (low < high && a[low] <= pivot) {
            ++low;
        }
        a[high] = a[low];               // 移到右侧，high 处空出
    }
    a[low] = pivot;                     // 枢轴归位
    return low;                         // 返回枢轴最终所在下标
}

// 快速排序：对区间 a[low..high] 进行升序排序。
void quickSort(int a[], int low, int high) {
    if (low < high) {                   // 区间含两个及以上元素才需划分
        int pos = partition(a, low, high);
        quickSort(a, low, pos - 1);     // 递归排序左半部分
        quickSort(a, pos + 1, high);    // 递归排序右半部分
    }
}

#endif

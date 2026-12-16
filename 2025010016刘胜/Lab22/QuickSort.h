#ifndef QUICKSORT_H
#define QUICKSORT_H

// 一趟划分：以 a[low] 为枢轴，将区间 a[low..high] 划分为左侧 <= 枢轴、右侧 >= 枢轴。
// 返回枢轴最终所在下标。
int partition(int a[], int low, int high) {
    int pivot = a[low];                 // 选取首元素为枢轴
    while (low < high) {
        while (low < high && a[high] >= pivot) {
            --high;                     // 从右向左找第一个小于枢轴的元素
        }
        a[low] = a[high];               // 将该元素移到左侧
        while (low < high && a[low] <= pivot) {
            ++low;                      // 从左向右找第一个大于枢轴的元素
        }
        a[high] = a[low];               // 将该元素移到右侧
    }
    a[low] = pivot;                     // 枢轴归位
    return low;
}

// 快速排序：对区间 a[low..high] 进行升序排序。
void quickSort(int a[], int low, int high) {
    if (low < high) {
        int pos = partition(a, low, high);  // 一趟划分，枢轴落在最终位置
        quickSort(a, low, pos - 1);         // 递归排序左子区间
        quickSort(a, pos + 1, high);        // 递归排序右子区间
    }
}

#endif
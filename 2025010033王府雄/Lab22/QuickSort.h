#ifndef QUICKSORT_H
#define QUICKSORT_H

// 一趟划分：以 a[low] 为枢轴，将区间 a[low..high] 划分为左 <= 枢轴、右 >= 枢轴，
// 返回枢轴最终所在下标。
int partition(int a[], int low, int high) {
    int pivot = a[low];          // 选取 a[low] 为枢轴
    int i = low;                 // i 指向当前应放置 <= pivot 元素的位置
    for (int j = low + 1; j <= high; ++j) {
        if (a[j] <= pivot) {     // 找到比枢轴小（或相等）的元素
            ++i;
            int temp = a[i];
            a[i] = a[j];
            a[j] = temp;         // 交换到左侧区域
        }
    }
    // 此时 a[low..i] 全部 <= pivot，a[i+1..high] 全部 > pivot
    int temp = a[low];
    a[low] = a[i];
    a[i] = temp;                 // 枢轴放到最终位置 i
    return i;
}

// 快速排序：对区间 a[low..high] 进行升序排序。
void quickSort(int a[], int low, int high) {
    if (low >= high) {
        return;                  // 区间为空或只有一个元素，递归出口
    }
    int pivotIndex = partition(a, low, high);
    quickSort(a, low, pivotIndex - 1);      // 递归排序左子区间
    quickSort(a, pivotIndex + 1, high);     // 递归排序右子区间
}

#endif

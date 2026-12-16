#ifndef QUICKSORT_H
#define QUICKSORT_H

// 一趟划分：以 a[low] 为枢轴，将区间 a[low..high] 划分为左 <= 枢轴、右 >= 枢轴，
// 返回枢轴最终所在下标。
int partition(int a[], int low, int high) {
    int pivot = a[low];              // 枢轴先存起来，low 位置空出来供交换
    while (low < high) {
        while (low < high && a[high] >= pivot) {
            --high;                  // 右侧不小于枢轴，继续左移
        }
        a[low] = a[high];            // 比枢轴小的搬到左边空位
        while (low < high && a[low] <= pivot) {
            ++low;                   // 左侧不大于枢轴，继续右移
        }
        a[high] = a[low];            // 比枢轴大的搬到右边空位
    }
    a[low] = pivot;                  // 枢轴归位
    return low;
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

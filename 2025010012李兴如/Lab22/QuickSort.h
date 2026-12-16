#ifndef QUICKSORT_H
#define QUICKSORT_H

// 一趟划分：以 a[low] 为枢轴，将区间 a[low..high] 划分为左 <= 枢轴、右 >= 枢轴，
// 返回枢轴最终所在下标。
int partition(int a[], int low, int high) {
    int pivot=a[low];
    int p=low-1;
    for (int i=low+1;i<=high;i++) {
        if (a[i]<=pivot) {
            p++;
            int temp=a[i];
            a[i]=a[p];
            a[p]=temp;
        }
    }
    int temp=a[low];
    a[low]=a[p+1];
    a[p+1]=temp;
    return p+1;
}

// 快速排序：对区间 a[low..high] 进行升序排序。
void quickSort(int a[], int low, int high) {
    if (low < high) {
        int data=partition(a, low, high);
        quickSort(a, low, data-1);
        quickSort(a, data+1, high);
    }
}

#endif

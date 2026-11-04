#include <iostream>
#include <algorithm> 
using namespace std;
// 1. SELECTION SORT - O(N^2) 
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_index]) {min_index = j;}
        }
        if (min_index != i) {swap(arr[min_index], arr[i]);}
    }
}
// 2. BUBBLE SORT - O(N^2)
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) 
            {swap(arr[j], arr[j + 1]);}
        }
    }
}
//3. INSERTION SORT - O(N^2) (TH tốt nhất O(N) khi mảng đã sắp xếp)
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}
// 4. MERGE SORT - O(N log N) 
void merge(int arr[], int l, int m, int r) { 
    int *b, *c; 
    b = new int[m - l + 1]; 
    c = new int[r - m];

    for (int i = l; i <= r; i++) {
        if (i <= m) b[i - l] = arr[i]; 
        else c[i - m - 1] = arr[i]; 
    }
    int i = 0, j = 0, k = l; 
    while (i < m - l + 1 && j < r - m) {
        if (b[i] < c[j]) arr[k] = b[i++]; 
        else arr[k] = c[j++]; 
        k++;
    }
    while (i < m - l + 1) {arr[k++] = b[i++];}
    while (j < r - m) {arr[k++] = c[j++];}

    delete[] b; 
    delete[] c;// Giải phóng bộ nhớ động
}
void mergeSort(int arr[], int l, int r) { 
    if (r <= l) return;
    int m = (l + r) / 2;
    mergeSort(arr, l, m); 
    mergeSort(arr, m + 1, r); 
    merge(arr, l, m, r); 
}
// 5. QUICK SORT 
//- Tốt nhất / Trung bình: O(N log N)
//- Tệ nhất: O(N^2)
int partition(int arr[], int l, int h) {
    int pivot = arr[h];
    int i = l - 1;

    for (int j = l; j <= h - 1; j++) {
        if (arr[j] < pivot) {
            i = i + 1;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[h]);
    return i + 1;
}
void quickSort(int arr[], int l, int h) {
    if (l < h) {
        int pivotIndex = partition(arr, l, h);
        quickSort(arr, l, pivotIndex - 1);
        quickSort(arr, pivotIndex + 1, h);
    }
}

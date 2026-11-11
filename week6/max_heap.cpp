// 1.Thêm phần tử
// Best: O(1), Average/Worst: O(logN)
void swim(int *a, int k) { 
    while (k > 1 && a[k/2] < a[k]) {          // Min-Heap: a[k/2] > a[k]
        swap(a[k/2], a[k]);
        k = k/2;
    }
}
void insert(int *a, int &n, int x) {
    n++;
    a[n] = x;
    swim(a, n);
}
// 2.Xóa phần tử 
// Best: O(1), Average/Worst: O(logN)
void sink(int *a, int n, int k) {
    while (2*k <= n) {
        int j = 2*k; 
        if (j < n && a[j] < a[j + 1]) {j++;}
        if (a[k] >= a[j]) break;
        swap(a[k], a[j]);
        k = j;
    }
}
int delMax(int *a, int &n) {
    int max = a[1];
    swap(a[1], a[n]);
    n--;
    sink(a, n, 1);
    return max;
}
// 3.Heap Sort
// O(NlogN)
void heapSort(int *a, int n) { 
    for (int k = n / 2; k >= 1; k--) {sink(a, n, k);} // Xây dựng Max-Heap từ mảng ban đầu (từ n/2 về 1)
    while (n > 1) {
        swap(a[1], a[n]); // Đẩy phần tử max về cuối
        n--;              
        sink(a, n, 1);   
    }
}

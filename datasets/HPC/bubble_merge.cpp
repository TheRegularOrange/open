// g++ -fopenmp filenam.cpp -o filename
// ./filename

#include <iostream>
#include <vector>
#include <cstdlib>

#ifdef _OPENMP
#include <omp.h>
#else
#include <chrono>
#endif

using namespace std;

// ---------- Timer Wrapper ----------
double get_time() {
#ifdef _OPENMP
    return omp_get_wtime();
#else
    static auto start = chrono::high_resolution_clock::now();
    auto now = chrono::high_resolution_clock::now();
    chrono::duration<double> diff = now - start;
    return diff.count();
#endif
}

// ---------- Utility ----------
void swap_val(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

// ---------- Sequential Bubble Sort ----------
void bubble_sort_seq(vector<int> &arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap_val(arr[j], arr[j + 1]);
            }
        }
    }
}

// ---------- Parallel Bubble Sort ----------
void bubble_sort_parallel(vector<int> &arr) {
    int n = arr.size();

    for (int i = 0; i < n; i++) {

        #pragma omp parallel for
        for (int j = 0; j < n - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                swap_val(arr[j], arr[j + 1]);
            }
        }

        #pragma omp parallel for
        for (int j = 1; j < n - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                swap_val(arr[j], arr[j + 1]);
            }
        }
    }
}

// ---------- Merge ----------
void merge(vector<int> &arr, int l, int m, int r) {
    vector<int> temp;
    int i = l, j = m + 1;

    while (i <= m && j <= r) {
        if (arr[i] < arr[j])
            temp.push_back(arr[i++]);
        else
            temp.push_back(arr[j++]);
    }

    while (i <= m) temp.push_back(arr[i++]);
    while (j <= r) temp.push_back(arr[j++]);

    for (int k = 0; k < temp.size(); k++)
        arr[l + k] = temp[k];
}

// ---------- Sequential Merge Sort ----------
void merge_sort_seq(vector<int> &arr, int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        merge_sort_seq(arr, l, m);
        merge_sort_seq(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// ---------- Parallel Merge Sort ----------
void merge_sort_parallel(vector<int> &arr, int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;

        #pragma omp task
        merge_sort_parallel(arr, l, m);

        #pragma omp task
        merge_sort_parallel(arr, m + 1, r);

        #pragma omp taskwait
        merge(arr, l, m, r);
    }
}

// ---------- Main ----------
int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n), temp;

    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    double start, end;

    // Sequential Bubble
    temp = arr;
    start = get_time();
    bubble_sort_seq(temp);
    end = get_time();
    cout << "Sequential Bubble Time: " << (end - start) << endl;

    // Parallel Bubble
    temp = arr;
    start = get_time();
    bubble_sort_parallel(temp);
    end = get_time();
    cout << "Parallel Bubble Time: " << (end - start) << endl;

    // Sequential Merge
    temp = arr;
    start = get_time();
    merge_sort_seq(temp, 0, n - 1);
    end = get_time();
    cout << "Sequential Merge Time: " << (end - start) << endl;

    // Parallel Merge
    temp = arr;
    start = get_time();

    #pragma omp parallel
    {
        #pragma omp single
        merge_sort_parallel(temp, 0, n - 1);
    }

    end = get_time();
    cout << "Parallel Merge Time: " << (end - start) << endl;

    return 0;
}
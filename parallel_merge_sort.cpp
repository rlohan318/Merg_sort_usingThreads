#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <random>

using namespace std;
using namespace chrono;

// ---------------- MERGE FUNCTION ----------------
void merge(vector<int>& arr, int left, int mid, int right) {
    vector<int> temp(right - left + 1);

    int i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j])
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }

    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];

    for (int i = 0; i < temp.size(); i++)
        arr[left + i] = temp[i];
}

// ---------------- SERIAL MERGE SORT ----------------
void serialMergeSort(vector<int>& arr, int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;

    serialMergeSort(arr, left, mid);
    serialMergeSort(arr, mid + 1, right);

    merge(arr, left, mid, right);
}

// ---------------- PARALLEL MERGE SORT ----------------
void parallelMergeSort(vector<int>& arr, int left, int right, int depth = 0) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;

    // Control thread explosion (VERY IMPORTANT)
    if (depth < thread::hardware_concurrency()) {
        thread t1(parallelMergeSort, ref(arr), left, mid, depth + 1);
        thread t2(parallelMergeSort, ref(arr), mid + 1, right, depth + 1);

        t1.join();
        t2.join();
    } else {
        serialMergeSort(arr, left, mid);
        serialMergeSort(arr, mid + 1, right);
    }

    merge(arr, left, mid, right);
}

// ---------------- MAIN ----------------
int main() {
    const int n = 200000;

    vector<int> arr(n), arr_copy;

    // Better random generator (not rand())
    mt19937 rng(random_device{}());
    uniform_int_distribution<int> dist(1, 1000000);

    for (int i = 0; i < n; i++)
        arr[i] = dist(rng);

    arr_copy = arr;

    // SERIAL
    auto start1 = high_resolution_clock::now();
    serialMergeSort(arr, 0, n - 1);
    auto end1 = high_resolution_clock::now();

    cout << "Serial Time: "
         << duration_cast<milliseconds>(end1 - start1).count()
         << " ms\n";

    // PARALLEL
    auto start2 = high_resolution_clock::now();
    parallelMergeSort(arr_copy, 0, n - 1);
    auto end2 = high_resolution_clock::now();

    cout << "Parallel Time: "
         << duration_cast<milliseconds>(end2 - start2).count()
         << " ms\n";

    return 0;
}
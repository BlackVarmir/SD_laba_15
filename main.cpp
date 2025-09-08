#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
using namespace std;
using namespace chrono;

// Bubble Sort
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; ++i)
        for (int j = 0; j < n - i - 1; ++j)
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
}

// Insertion Sort
void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; ++i) {
        int key = arr[i], j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

// Selection Sort
void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; ++i) {
        int min_idx = i;
        for (int j = i + 1; j < n; ++j)
            if (arr[j] < arr[min_idx])
                min_idx = j;
        swap(arr[i], arr[min_idx]);
    }
}

// Gnome Sort
void gnomeSort(vector<int>& arr) {
    int n = arr.size(), i = 0;
    while (i < n) {
        if (i == 0 || arr[i] >= arr[i - 1])
            ++i;
        else {
            swap(arr[i], arr[i - 1]);
            --i;
        }
    }
}

// Heap Sort
void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    if (l < n && arr[l] > arr[largest])
        largest = l;
    if (r < n && arr[r] > arr[largest])
        largest = r;
    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; --i)
        heapify(arr, n, i);
    for (int i = n - 1; i > 0; --i) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// Shell Sort
void shellSort(vector<int>& arr) {
    int n = arr.size();
    for (int gap = n / 2; gap > 0; gap /= 2)
        for (int i = gap; i < n; ++i) {
            int temp = arr[i], j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap)
                arr[j] = arr[j - gap];
            arr[j] = temp;
        }
}

// Quick Sort
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; ++j) {
        if (arr[j] < pivot) {
            ++i;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Merge Sort
void merge(vector<int>& arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; ++i)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; ++j)
        R[j] = arr[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];
}

void mergeSort(vector<int>& arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// Helper: Generate random array
vector<int> generateRandomArray(int n) {
    vector<int> arr(n);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 10000);
    for (int& x : arr)
        x = dis(gen);
    return arr;
}

// Measure time
long long measureTime(void (*sortFunc)(vector<int>&), vector<int> arr) {
    auto start = high_resolution_clock::now();
    sortFunc(arr);
    auto end = high_resolution_clock::now();
    return duration_cast<milliseconds>(end - start).count();
}

int main() {
    vector<int> sizes = {10, 100, 50000};
    vector<string> algNames = {
        "Bubble", "Insertion", "Selection", "Gnome", "Heap", "Shell", "Quick", "Merge"
    };
    for (int n : sizes) {
        cout << "\nSize n=" << n << ":\n";
        vector<pair<string, long long>> results;
        vector<int> original = generateRandomArray(n);

        results.push_back({"Bubble", measureTime(bubbleSort, original)});
        results.push_back({"Insertion", measureTime(insertionSort, original)});
        results.push_back({"Selection", measureTime(selectionSort, original)});
        results.push_back({"Gnome", measureTime(gnomeSort, original)});
        results.push_back({"Heap", measureTime(heapSort, original)});
        results.push_back({"Shell", measureTime(shellSort, original)});
        results.push_back({"Quick", measureTime([](vector<int>& arr) { quickSort(arr, 0, arr.size() - 1); }, original)});
        results.push_back({"Merge", measureTime([](vector<int>& arr) { mergeSort(arr, 0, arr.size() - 1); }, original)});

        long long minTime = LLONG_MAX, maxTime = LLONG_MIN;
        string bestAlg, worstAlg;
        for (auto& [name, time] : results) {
            cout << name << " Sort: " << time << " ms\n";
            if (time < minTime) {
                minTime = time;
                bestAlg = name;
            }
            if (time > maxTime) {
                maxTime = time;
                worstAlg = name;
            }
        }
        cout << "Best: " << bestAlg << " (" << minTime << " ms), Worst: " << worstAlg << " (" << maxTime << " ms)\n";
    }
    return 0;
}

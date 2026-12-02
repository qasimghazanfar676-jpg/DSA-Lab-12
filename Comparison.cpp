#include <iostream>
#include <iomanip>
#include <utility>

// Counters (element comparisons only; index checks / loop conditions not counted)
int cmpCount = 0, swapCount = 0, shiftCount = 0;

void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i)
        for (int j = 0; j < n - 1 - i; ++j) {
            cmpCount++;
            if (a[j] > a[j + 1]) { std::swap(a[j], a[j + 1]); swapCount++; }
        }
}
void bubbleSortOptimized(int a[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            cmpCount++;
            if (a[j] > a[j + 1]) { std::swap(a[j], a[j + 1]); swapCount++; swapped = true; }
        }
        if (!swapped) break;
    }
}
void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int m = i;
        for (int j = i + 1; j < n; ++j) { cmpCount++; if (a[j] < a[m]) m = j; }
        if (m != i) { std::swap(a[i], a[m]); swapCount++; }
    }
}
void insertionSort(int a[], int n) {
    for (int i = 1; i < n; ++i) {
        int key = a[i], j = i - 1;
        while (j >= 0) {
            cmpCount++;
            if (a[j] > key) { a[j + 1] = a[j]; shiftCount++; j--; }
            else break;
        }
        a[j + 1] = key;
    }
}
int partition(int a[], int low, int high) {
    int pivot = a[high], i = low - 1;
    for (int j = low; j < high; ++j) {
        cmpCount++;
        if (a[j] <= pivot) {
            i++;
            if (i != j) { std::swap(a[i], a[j]); swapCount++; }   // count real swaps only
        }
    }
    if (i + 1 != high) { std::swap(a[i + 1], a[high]); swapCount++; }
    return i + 1;
}
void quickSort(int a[], int low, int high) {
    if (low < high) {
        int p = partition(a, low, high);
        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}
void quickSortWrapper(int a[], int n) { quickSort(a, 0, n - 1); }

// Verification: ascending order AND same multiset of values (no library functions)
bool isAscending(const int a[], int n) {
    for (int i = 1; i < n; ++i) if (a[i - 1] > a[i]) return false;
    return true;
}
int countValue(const int a[], int n, int v) {
    int c = 0;
    for (int i = 0; i < n; ++i) if (a[i] == v) c++;
    return c;
}
bool sameFrequencies(const int orig[], const int a[], int n) {
    for (int i = 0; i < n; ++i)
        if (countValue(orig, n, orig[i]) != countValue(a, n, orig[i])) return false;
    return true;
}

typedef void (*SortFn)(int[], int);

int main() {
    const char* algoName[] = {"Bubble", "BubbleOpt", "Selection", "Insertion", "Quick"};
    SortFn algo[] = {bubbleSort, bubbleSortOptimized, selectionSort, insertionSort, quickSortWrapper};

    const char* testName[] = {"Mixed {6,2,4,5,1}", "Sorted {1,2,4,5,6}", "Reverse {6,5,4,2,1}",
                              "Rep/Neg {4,-1,4,2,-1}", "Single {7}", "Empty (n=0)"};
    int data[6][5] = {{6, 2, 4, 5, 1}, {1, 2, 4, 5, 6}, {6, 5, 4, 2, 1},
                      {4, -1, 4, 2, -1}, {7, 0, 0, 0, 0}, {0, 0, 0, 0, 0}};
    int size[6] = {5, 5, 5, 5, 1, 0};

    std::cout << "Element comparisons | swaps (shifts for insertion) | verified\n";
    std::cout << std::left << std::setw(23) << "Test";
    for (int a = 0; a < 5; ++a) std::cout << std::setw(16) << algoName[a];
    std::cout << "\n" << std::string(103, '-') << "\n";

    bool allOk = true;
    for (int t = 0; t < 6; ++t) {
        std::cout << std::left << std::setw(23) << testName[t];
        for (int a = 0; a < 5; ++a) {
            int arr[8];                                   // fresh copy each time
            for (int i = 0; i < size[t]; ++i) arr[i] = data[t][i];
            cmpCount = swapCount = shiftCount = 0;
            algo[a](arr, size[t]);
            bool ok = isAscending(arr, size[t]) && sameFrequencies(data[t], arr, size[t]);
            allOk = allOk && ok;
            int moves = (a == 3) ? shiftCount : swapCount;
            std::string cell = std::to_string(cmpCount) + " | " + std::to_string(moves)
                               + (ok ? " OK" : " FAIL");
            std::cout << std::setw(16) << cell;
        }
        std::cout << "\n";
    }
    std::cout << "\nAll results ascending with unchanged value frequencies: "
              << (allOk ? "YES" : "NO") << "\n";
    return 0;
}

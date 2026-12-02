#include <iostream>

void printArray(const int arr[], int n) {
    for (int i = 0; i < n; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}

void insertionSort(int arr[], int n) {
    int comparisons = 0;
    int shifts = 0;
    std::cout << "--- Insertion Sort ---\n";
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                shifts++;
                j--;
            } else {
                break; // Failed value comparison stops shift loop
            }
        }
        arr[j + 1] = key;
        std::cout << "After key = " << key << " inserted: ";
        printArray(arr, n);
    }
    std::cout << "Total Comparisons: " << comparisons << ", Total Shifts: " << shifts << "\n\n";
}

int main() {
    int mixed[] = {6, 2, 4, 5, 1};
    int sorted[] = {1, 2, 4, 5, 6};
    int nearlySorted[] = {1, 2, 4, 3, 5};
    int reverseSorted[] = {6, 5, 4, 2, 1};
    int n = 5;

    int arr[5];

    std::cout << "=== Mixed Input {6, 2, 4, 5, 1} ===\n";
    for (int i = 0; i < n; ++i) arr[i] = mixed[i];
    insertionSort(arr, n);

    std::cout << "=== Already Sorted Input {1, 2, 4, 5, 6} ===\n";
    for (int i = 0; i < n; ++i) arr[i] = sorted[i];
    insertionSort(arr, n);

    std::cout << "=== Nearly Sorted Input {1, 2, 4, 3, 5} ===\n";
    for (int i = 0; i < n; ++i) arr[i] = nearlySorted[i];
    insertionSort(arr, n);

    std::cout << "=== Reverse Sorted Input {6, 5, 4, 2, 1} ===\n";
    for (int i = 0; i < n; ++i) arr[i] = reverseSorted[i];
    insertionSort(arr, n);

    return 0;
}
#include <iostream>
#include <utility>

void printArray(const int arr[], int n) {
    for (int i = 0; i < n; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}

void selectionSort(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;
    std::cout << "--- Selection Sort ---\n";
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j) {
            comparisons++;
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            std::swap(arr[i], arr[minIdx]);
            swaps++;
        }
        std::cout << "Pass " << i + 1 << ": ";
        printArray(arr, n);
    }
    std::cout << "Total Comparisons: " << comparisons << ", Total Swaps: " << swaps << "\n\n";
}

int main() {
    int test1[] = {6, 2, 4, 5, 1};
    int test2[] = {1, 2, 4, 5, 6};
    int n = 5;

    std::cout << "=== TESTING SELECTION SORT: {6, 2, 4, 5, 1} ===\n\n";
    int arrCopy[5];
    for (int i = 0; i < n; ++i) arrCopy[i] = test1[i];
    selectionSort(arrCopy, n);

    std::cout << "=== TESTING SELECTION SORT: {1, 2, 4, 5, 6} ===\n\n";
    for (int i = 0; i < n; ++i) arrCopy[i] = test2[i];
    selectionSort(arrCopy, n);

    return 0;
}
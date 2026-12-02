#include <iostream>
#include <utility>

void printArray(const int arr[], int n) {
    for (int i = 0; i < n; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}

void bubbleSort(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;
    std::cout << "--- Standard Bubble Sort ---\n";
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swaps++;
            }
        }
        std::cout << "Pass " << i + 1 << ": ";
        printArray(arr, n);
    }
    std::cout << "Total Comparisons: " << comparisons << ", Total Swaps: " << swaps << "\n\n";
}

void bubbleSortOptimized(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;
    std::cout << "--- Optimized Bubble Sort ---\n";
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swaps++;
                swapped = true;
            }
        }
        std::cout << "Pass " << i + 1 << ": ";
        printArray(arr, n);
        
        if (!swapped) {
            std::cout << "Early termination at Pass " << i + 1 << " (No swaps performed).\n";
            break;
        }   }
    std::cout << "Total Comparisons: " << comparisons << ", Total Swaps: " << swaps << "\n\n";
}
int main() {
    int test1[] = {6, 2, 4, 5, 1};
    int n1 = 5;

    std::cout << "=== TESTING ARRAY 1: {6, 2, 4, 5, 1} ===\n\n";
    int copy1[5];
    for (int i = 0; i < n1; ++i) copy1[i] = test1[i];
    bubbleSort(copy1, n1);

    for (int i = 0; i < n1; ++i) copy1[i] = test1[i];
    bubbleSortOptimized(copy1, n1);

    int test2[] = {1, 2, 4, 5, 6};
    int n2 = 5;

    std::cout << "=== TESTING ARRAY 2 (Sorted): {1, 2, 4, 5, 6} ===\n\n";
    for (int i = 0; i < n2; ++i) copy1[i] = test2[i];
    bubbleSort(copy1, n2);

    for (int i = 0; i < n2; ++i) copy1[i] = test2[i];
    bubbleSortOptimized(copy1, n2);

    return 0;
}
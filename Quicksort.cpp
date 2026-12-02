#include <iostream>
#include <utility>

int globalComparisons = 0;

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; ++j) {
        globalComparisons++;
        if (arr[j] <= pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);

        std::cout << "Partitioned around Pivot = " << arr[p] 
                  << " at Index = " << p 
                  << " | Recursive Ranges -> Left: [" << low << ", " << p - 1 
                  << "], Right: [" << p + 1 << ", " << high << "]\n"
                  << "Array State: ";
        for (int k = low; k <= high; ++k) {
            if (k == p) std::cout << "[" << arr[k] << "] ";
            else std::cout << arr[k] << " ";
        }
        std::cout << "\n\n";

        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

void runQuickSortTest(int arr[], int n, const char* label) {
    globalComparisons = 0;
    std::cout << "=== Quick Sort: " << label << " ===\n";
    if (n > 0) {
        quickSort(arr, 0, n - 1);
    } else {
        // Logical empty array boundary test (low = 0, high = -1)
        quickSort(arr, 0, -1);
    }
    std::cout << "Total Pivot Comparisons: " << globalComparisons << "\n\n";
}

int main() {
    int mixed[] = {6, 2, 4, 5, 3};
    runQuickSortTest(mixed, 5, "Mixed Order {6, 2, 4, 5, 3}");

    int sorted[] = {1, 2, 3, 4, 5};
    runQuickSortTest(sorted, 5, "Sorted {1, 2, 3, 4, 5}");

    int reverse[] = {5, 4, 3, 2, 1};
    runQuickSortTest(reverse, 5, "Reverse Sorted {5, 4, 3, 2, 1}");

    int repeated[] = {3, 3, 3, 3, 3};
    runQuickSortTest(repeated, 5, "Repeated {3, 3, 3, 3, 3}");

    int single[] = {7};
    runQuickSortTest(single, 1, "Single Element {7}");

    int emptyAllocated[1];
    runQuickSortTest(emptyAllocated, 0, "Logical Empty Array (n=0, low=0, high=-1)");

    return 0;
}
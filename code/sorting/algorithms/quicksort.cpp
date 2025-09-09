#include "quicksort.hpp"
using namespace std;

int medianOfThree(vector<int>& arr, int left, int right) {
    int mid = left + (right - left) / 2;
    if (arr[left] > arr[mid]) swap(arr[left], arr[mid]);
    if (arr[left] > arr[right]) swap(arr[left], arr[right]);
    if (arr[mid] > arr[right]) swap(arr[mid], arr[right]);
    swap(arr[mid], arr[right - 1]);
    return arr[right - 1];
}

int partition(vector<int>& arr, int left, int right) {
    int pivot = medianOfThree(arr, left, right);
    int i = left, j = right - 1;
    while (true) {
        while (arr[++i] < pivot);
        while (arr[--j] > pivot);
        if (i < j) swap(arr[i], arr[j]);
        else break;
    }
    swap(arr[i], arr[right - 1]);
    return i;
}

void quickSortHelper(vector<int>& arr, int left, int right) {
    if (left + 10 <= right) {
        int pivotIndex = partition(arr, left, right);
        quickSortHelper(arr, left, pivotIndex - 1);
        quickSortHelper(arr, pivotIndex + 1, right);
    } else {
        for (int p = left + 1; p <= right; p++) {
            int tmp = arr[p];
            int j = p;
            while (j > left && arr[j - 1] > tmp) {
                arr[j] = arr[j - 1];
                --j;
            }
            arr[j] = tmp;
        }
    }
}

void quickSort(vector<int>& arr) {
    if (!arr.empty()) quickSortHelper(arr, 0, arr.size() - 1);
}

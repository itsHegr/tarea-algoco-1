#include "insertionsort.hpp"
using namespace std;

void insertionSort(vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            if (j == 0) { // evitar underflow
                j--;
                break;
            }
            j--;
        }
        arr[j + 1] = key;
    }
}

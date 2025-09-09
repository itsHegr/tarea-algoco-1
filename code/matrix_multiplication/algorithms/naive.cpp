#include <vector>
using namespace std;

typedef vector<vector<int>> Matrix;

// Multiplicación de matrices clásica (Naive O(n^3))
Matrix mult(const Matrix &arr, const Matrix &brr) {
    int n = arr.size();
    Matrix res(n, vector<int>(n, 0));
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            for(int k = 0; k < n; k++) {
                res[i][j] += arr[i][k] * brr[k][j];
            }
        }
    }
    return res;
}

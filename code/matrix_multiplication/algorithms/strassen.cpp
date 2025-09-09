// src del algoritmo> https://www.geeksforgeeks.org/strassens-matrix-multiplication-algorithm-implementation/
// CPP program to implement Strassen’s Matrix Multiplication Algorithm

#include <vector>
#include <stdexcept>
using namespace std;

typedef vector<vector<int>> Matrix;

// suma/resta de matrices
Matrix addMatrix(Matrix A, Matrix B, int split_index, int multiplier) {
    for (int i = 0; i < split_index; i++) {
        for (int j = 0; j < split_index; j++) {
            A[i][j] += multiplier * B[i][j];
        }
    }
    return A;
}

// multiplicación Strassen
Matrix strassenMultiply(const Matrix& A, const Matrix& B) {
    int row1 = A.size();
    int col1 = A[0].size();
    int row2 = B.size();
    int col2 = B[0].size();

    if (col1 != row2) {
        throw invalid_argument("El número de columnas de A debe ser igual al número de filas de B");
    }

    vector<int> row_result(col2, 0);
    Matrix result(row1, row_result);

    if (col1 == 1) {
        result[0][0] = A[0][0] * B[0][0];
    } else {
        int split = col1 / 2;
        vector<int> empty_row(split, 0);

        Matrix a00(split, empty_row), a01(split, empty_row), a10(split, empty_row), a11(split, empty_row);
        Matrix b00(split, empty_row), b01(split, empty_row), b10(split, empty_row), b11(split, empty_row);

        for (int i = 0; i < split; i++) {
            for (int j = 0; j < split; j++) {
                a00[i][j] = A[i][j];
                a01[i][j] = A[i][j + split];
                a10[i][j] = A[i + split][j];
                a11[i][j] = A[i + split][j + split];
                b00[i][j] = B[i][j];
                b01[i][j] = B[i][j + split];
                b10[i][j] = B[i + split][j];
                b11[i][j] = B[i + split][j + split];
            }
        }

        Matrix p = strassenMultiply(a00, addMatrix(b01, b11, split, -1));
        Matrix q = strassenMultiply(addMatrix(a00, a01, split, 1), b11);
        Matrix r = strassenMultiply(addMatrix(a10, a11, split, 1), b00);
        Matrix s = strassenMultiply(a11, addMatrix(b10, b00, split, -1));
        Matrix t = strassenMultiply(addMatrix(a00, a11, split, 1), addMatrix(b00, b11, split, 1));
        Matrix u = strassenMultiply(addMatrix(a01, a11, split, -1), addMatrix(b10, b11, split, 1));
        Matrix v = strassenMultiply(addMatrix(a00, a10, split, -1), addMatrix(b00, b01, split, 1));

        Matrix c00 = addMatrix(addMatrix(addMatrix(t, s, split, 1), u, split, 1), q, split, -1);
        Matrix c01 = addMatrix(p, q, split, 1);
        Matrix c10 = addMatrix(r, s, split, 1);
        Matrix c11 = addMatrix(addMatrix(addMatrix(t, p, split, 1), r, split, -1), v, split, -1);

        for (int i = 0; i < split; i++) {
            for (int j = 0; j < split; j++) {
                result[i][j] = c00[i][j];
                result[i][j + split] = c01[i][j];
                result[i + split][j] = c10[i][j];
                result[i + split][j + split] = c11[i][j];
            }
        }
    }
    return result;
}

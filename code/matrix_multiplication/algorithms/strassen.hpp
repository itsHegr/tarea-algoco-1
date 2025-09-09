#ifndef STRASSEN_HPP
#define STRASSEN_HPP

#include <vector>
using namespace std;

typedef vector<vector<int>> Matrix;

// Suma/resta de matrices (multiplier = 1 para suma, -1 para resta)
Matrix addMatrix(Matrix A, Matrix B, int split_index, int multiplier = 1);

// Multiplicación de matrices con Strassen
Matrix strassenMultiply(const Matrix& A, const Matrix& B);

#endif

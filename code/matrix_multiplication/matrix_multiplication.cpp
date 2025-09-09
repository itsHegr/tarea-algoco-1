#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <string>
#include <sys/resource.h>
#include <filesystem>

#include "algorithms/naive.hpp"
#include "algorithms/strassen.hpp"

using namespace std;
using namespace chrono;
namespace fs = filesystem;

typedef vector<vector<int>> Matrix;

// Leer una matriz desde archivo
Matrix leerMatriz(const string& filename) {
    Matrix mat;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error al abrir archivo: " << filename << endl;
        return mat;
    }
    string line;
    while (getline(file, line)) {
        istringstream iss(line);
        vector<int> row;
        int num;
        while (iss >> num) {
            row.push_back(num);
        }
        if (!row.empty()) {
            mat.push_back(row);
        }
    }
    return mat;
}

// Escribir una matriz en archivo
void escribirMatriz(const Matrix& mat, const string& filename) {
    ofstream file(filename);
    for (const auto& fila : mat) {
        for (int num : fila)
            file << num << " ";
        file << "\n";
    }
}

// Obtener memoria usada (en KB)
long getMemUsageKB() {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    return usage.ru_maxrss;
}

// Ejecutar un algoritmo de multiplicación
void ejecutarAlgoritmo(
    const string& nombre_algoritmo,
    const Matrix& A,
    const Matrix& B,
    const string& nombre_archivo_base,
    ofstream& out_medir
) {
    cout << "Procesando " << nombre_archivo_base << " con " << nombre_algoritmo << "..." << endl;

    auto start = high_resolution_clock::now();

    Matrix resultado;

    if (nombre_algoritmo == "naive") {
        resultado = mult(A, B);
    } else if (nombre_algoritmo == "strassen") {
        resultado = strassenMultiply(A, B);
    }

    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);
    long mem_used = getMemUsageKB();

    cout << "Tiempo: " << duration.count() / 1e6 << " segundos" << endl;
    cout << "Memoria usada: " << mem_used << " KB" << endl;

    string output_filename = "data/matrix_output/" + nombre_archivo_base + "_" + nombre_algoritmo + ".txt";
    escribirMatriz(resultado, output_filename);

    out_medir << nombre_archivo_base << "," << nombre_algoritmo << "," 
              << duration.count() << "," << mem_used << endl;
}

int main() {
    string input_dir = "data/matrix_input/";
    string measurements_file = "data/measurements/mediciones_matrix_multiplication.txt";

    ofstream out_medir(measurements_file);
    out_medir << "archivo,algoritmo,tiempo_microsegundos,memoria_KB" << endl;

    for (const auto& entry : fs::directory_iterator(input_dir)) {
        if (entry.is_regular_file()) {
            string filename = entry.path().filename().string();
            if (filename.find("_1.txt") != string::npos) {
                string base = filename.substr(0, filename.find("_1.txt"));
                string pathA = input_dir + base + "_1.txt";
                string pathB = input_dir + base + "_2.txt";

                Matrix A = leerMatriz(pathA);
                Matrix B = leerMatriz(pathB);

                ejecutarAlgoritmo("naive", A, B, base, out_medir);
                ejecutarAlgoritmo("strassen", A, B, base, out_medir);
            }
        }
    }

    out_medir.close();
    return 0;
}

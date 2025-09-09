#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <string>
#include <filesystem>
#include <sys/resource.h>
#include <algorithm>

#include "algorithms/insertionsort.hpp"
#include "algorithms/mergesort.hpp"
#include "algorithms/quicksort.hpp"
#include "algorithms/pandasort.hpp"

using namespace std;
using namespace chrono;
namespace fs = filesystem;

// Leer vector
vector<int> leerVector(const string& filename) {
    vector<int> arr;
    ifstream file(filename);
    int num;
    while (file >> num) arr.push_back(num);
    return arr;
}

// Escribir vector
void escribirVector(const vector<int>& arr, const string& filename) {
    ofstream file(filename);
    for (int num : arr) file << num << " ";
}

// Obtener memoria usada (en KB)
long getMemUsageKB() {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    return usage.ru_maxrss;
}

// Ejecutar un algoritmo de ordenamiento
void ejecutarAlgoritmo(
    const string& nombre_algoritmo,
    void (*algoritmo)(vector<int>&),
    const vector<int>& arreglo_original,
    const string& nombre_archivo_base,
    ofstream& out_medir
) {
    vector<int> arr = arreglo_original;  // Copiar arreglo original

    cout << "Procesando " << nombre_archivo_base << " con " << nombre_algoritmo << "..." << endl;

    auto start = high_resolution_clock::now();
    algoritmo(arr);
    auto stop = high_resolution_clock::now();

    auto duration = duration_cast<microseconds>(stop - start);
    double seconds = duration.count() / 1e6;

    cout << "Tiempo: " << seconds << " segundos" << endl;

    // Memoria usada
    long mem_used = getMemUsageKB();

    // Guardar resultados
    string output_filename = "data/array_output/" + nombre_archivo_base + "_" + nombre_algoritmo + ".txt";
    escribirVector(arr, output_filename);

    out_medir << nombre_archivo_base << "," << nombre_algoritmo << "," 
              << duration.count() << "," << mem_used << endl;
}

int main() {
    string input_dir = "data/array_input/";
    string measurements_file = "data/measurements/mediciones_sorting.txt";

    ofstream out_medir(measurements_file);
    out_medir << "archivo,algoritmo,tiempo_microsegundos,memoria_KB" << endl; // Encabezado

    for (const auto& entry : fs::directory_iterator(input_dir)) {
        if (entry.is_regular_file()) {
            string input_path = entry.path().string();
            string filename = entry.path().stem().string(); // sin extensión

            cout << "Procesando: " << filename << endl;

            vector<int> arr_original = leerVector(input_path);

            // Ejecutar cada algoritmo
            ejecutarAlgoritmo("insertionsort", insertionSort, arr_original, filename, out_medir);
            ejecutarAlgoritmo("mergesort", mergeSort, arr_original, filename, out_medir);
            ejecutarAlgoritmo("quicksort", quickSort, arr_original, filename, out_medir);
            ejecutarAlgoritmo("pandasort", pandaSort, arr_original, filename, out_medir);
            ejecutarAlgoritmo("stlsort", [](vector<int>& v) { sort(v.begin(), v.end()); }, arr_original, filename, out_medir);
        }
    }

    out_medir.close();
    return 0;
}

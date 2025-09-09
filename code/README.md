# Documentación

Este proyecto corresponde a la **Tarea 1** del curso, y contiene la implementación, análisis y visualización de resultados para **multiplicación de matrices** y **ordenamiento de arreglos unidimensionales**.  

Nombre: Pablo Acuña Haeger
Rol: 202273623-2

---
## Seccion especial: Panda sORT:
El algoritmo Panda Sort es una propuesta híbrida inspirada en técnicas de ordenamiento por bloques y en la fusión de colas de prioridad.
División en bloques: 
El arreglo de entrada se divide en bloques de tamaño aproximado a sqrt{n}, donde n es el número de elementos.

Esta elección busca equilibrar el costo entre el ordenamiento local y la posterior fusión de bloques, reduciendo la complejidad en comparación con un ordenamiento puramente cuadrático.

## Multiplicación de matrices

### Programa principal
- Archivo: `code/matrix_multiplication/matrix_multiplication.cpp`  
- Ejecuta la multiplicación de matrices usando diferentes algoritmos (naive, Strassen).  
- Entrada: archivos `.txt` ubicados en `code/matrix_multiplication/data/matrix_input/`  
- Salida:  
  - Resultados de matrices en `code/matrix_multiplication/data/matrix_output/`  
  - Mediciones de tiempo y memoria en `code/matrix_multiplication/data/measurements/`

### Scripts
- `code/matrix_multiplication/scripts/matrix_generator.py` 
  Genera los inputs de entrada
- `code/matrix_multiplication/scripts/plot_generator.py`  
  Lee los resultados de `measurements` y genera gráficos comparativos (tiempo y memoria) guardados en `data/plots/`.

---

## Ordenamiento de arreglo unidimensional

### Programa principal
- Archivo: `code/sorting/sorting.cpp`  
- Ejecuta algoritmos de ordenamiento (insertion sort, merge sort, quicksort, panda sort y STL sort).  
- Entrada: archivos `.txt` ubicados en `code/sorting/data/array_input/`  
- Salida:  
  - Arreglos ordenados en `code/sorting/data/array_output/`  
  - Mediciones de tiempo y memoria en `code/sorting/data/measurements/`

### Scripts
- `code/sorting/scripts/array_generator.py`
  Genera los diversos arreglos como input
- `code/sorting/scripts/plot_generator.py`  
  Lee los resultados de `measurements` y genera gráficos comparativos (tiempo y memoria) guardados en `data/plots/`.

---

## Make

Cada carpeta (`sorting` y `matrix_multiplication`) contiene su propio `Makefile`.  
Para compilar y limpiar los ejecutables:  

```bash
# Entrar a la carpeta correspondiente
cd code/sorting
make        # Compila el ejecutable
make clean  # Elimina el ejecutable
./sorting   # Ejecutable

cd code/matrix_multiplication
make
make clean
./multiply  # Ejecutable

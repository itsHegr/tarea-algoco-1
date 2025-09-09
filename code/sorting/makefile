# Nombre del compilador
CXX = g++

# Flags de compilación
CXXFLAGS = -Wall -Wextra -O2 -std=c++17

# Directorios
SRC_DIR = .
ALG_DIR = ./algorithms

# Archivos fuente
SRCS = $(SRC_DIR)/sorting.cpp $(ALG_DIR)/insertionsort.cpp $(ALG_DIR)/mergesort.cpp $(ALG_DIR)/quicksort.cpp $(ALG_DIR)/pandasort.cpp

# Ejecutable
TARGET = sorting

# Comando de build
all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -I$(ALG_DIR) -o $(TARGET) $(SRCS)

# Comando para limpiar los archivos generados
clean:
	rm -f $(TARGET)

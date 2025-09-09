# compilador
CXX = g++

# flags de compilación
CXXFLAGS = -Wall -Wextra -O2 -std=c++17

# directorios
SRC_DIR = .
ALG_DIR = ./algorithms

# archivos fuente
SRCS = $(SRC_DIR)/matrix_multiplication.cpp $(ALG_DIR)/naive.cpp $(ALG_DIR)/strassen.cpp

# ejecutable
TARGET = multiply

# comando de build
all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -I$(ALG_DIR) -o $(TARGET) $(SRCS)

# comando para limpiar los archivos generados
clean:
	rm -f $(TARGET)

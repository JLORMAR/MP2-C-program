# To compile the program use $make
# To remove executable and clean folder .o files $make clean

# Variables del compilador y opciones
CC = gcc
# -Wall -Wextra (enables warnings and extra ones for debugging)
# -O2 --> Opt level 2 --> for speed and execution performance without increasing compile time much
CFLAGS = -Wall -Wextra -O2 -Isrc -I/usr/local/include
LDFLAGS = -L/usr/local/lib
LDLIBS = -ltrexio -lm

# Directorios y archivos
SRC = src/main.c src/mp2_hf.c
TARGET = my_co

# Regla principal (por defecto al ejecutar 'make')
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRC) -o $(TARGET) $(LDLIBS)

# Regla para limpiar archivos ejecutables y objetos
clean:
	rm -f $(TARGET) *.o src/*.o

.PHONY: all clean

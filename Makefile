# To compile the program use $make
# To remove executable and clean folder .o files $make clean
# Variables del compilador y opciones
CC = gcc
CFLAGS = -Wall -Wextra -O2 -I/usr/local/include
LDFLAGS = -L/usr/local/lib
LDLIBS = -ltrexio

# Directorios y archivos
SRC = src/main.c
TARGET = my_co

# Regla principal (por defecto al ejecutar 'make')
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRC) -o $(TARGET) $(LDLIBS)

# Regla para limpiar archivos ejecutables y objetos
clean:
	rm -f $(TARGET) *.o

.PHONY: all clean
# To compile the program use $make
# To remove executable and clean folder .o files $make clean
# Do both by $make clean && make

# Compiler variables and options
CC = gcc
# -Wall -Wextra (enables warnings and extra ones for debugging)
# -O2 / -O3 --> Opt level 2/3 --> for speed and execution performance without increasing compile time (interesting to check!!)
CFLAGS = -Wall -Wextra -O2 -Isrc -I/usr/local/include
LDFLAGS = -L/usr/local/lib
LDLIBS = -ltrexio -lm

# directories and data
SRC = src/main.c src/mp2_hf.c
TARGET = hf_mp2_trexio_reader

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRC) -o $(TARGET) $(LDLIBS)

# Run complete test suite (unit tests and integration tests)
test: $(TARGET)
	$(MAKE) -C tests all

# to clean executable files and object files
clean:
	rm -f $(TARGET) *.o src/*.o
	$(MAKE) -C tests clean

.PHONY: all test clean

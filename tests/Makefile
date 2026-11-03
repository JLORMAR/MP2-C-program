CC = gcc
CFLAGS = -Wall -Wextra -O2 -I../src -I/usr/local/include
LDFLAGS = -L/usr/local/lib
LDLIBS = -ltrexio -lm

UNIT_SRC = unit/test_mp2_math.c ../src/mp2_hf.c
UNIT_TARGET = unit/run_unit

EXEC = ../hf_mp2_trexio_reader

all: unit integration

unit: $(UNIT_TARGET)
	./$(UNIT_TARGET)

$(UNIT_TARGET): $(UNIT_SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) $(UNIT_SRC) -o $(UNIT_TARGET) $(LDLIBS)

integration: $(EXEC)
	bash integration/test_executable.sh

$(EXEC):
	$(MAKE) -C ..

clean:
	rm -f $(UNIT_TARGET)

.PHONY: all unit integration clean $(EXEC)
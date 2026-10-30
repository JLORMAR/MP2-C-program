CC = gcc
CFLAGS = -Wall -Wextra -O2 -I../src -I/usr/local/include
LDFLAGS = -L/usr/local/lib
LDLIBS = -ltrexio -lm

UNIT_SRC = unit/test_mp2_math.c ../src/mp2_hf.c
UNIT_TARGET = unit/run_unit

all: unit integration

unit: $(UNIT_TARGET)
	./$(UNIT_TARGET)

$(UNIT_TARGET): $(UNIT_SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) $(UNIT_SRC) -o $(UNIT_TARGET) $(LDLIBS)

integration:
	bash integration/test_executable.sh

clean:
	rm -f $(UNIT_TARGET)

.PHONY: all unit integration clean
# Installation and Execution Guide

This guide details the prerequisites, compilation, execution, and testing procedures for the Hartree-Fock and MP2 energy calculator (`hf_mp2_trexio_reader`).

---

## 1. Prerequisites

To build and run this program, you will need:

* **C Compiler**: `gcc` (version 9 or higher recommended) or `clang` with C99 support.
* **Build System**: GNU `make`.
* **TREXIO Library**: `libtrexio` (v2.6.x or newer).
* **C Standard Math Library**: `libm` (standard on Unix/Linux).
* **HDF5**: (Optional/Recommended) required by TREXIO for reading `.h5` files.

---

## 2. Installing Dependencies

### Ubuntu / Debian
```bash
sudo apt-get update
sudo apt-get install -y build-essential libhdf5-dev
```

### Installing TREXIO (from source)
If TREXIO is not yet installed on your system, you can build and install it using the included `trexio-2.6.1` directory:

```bash
cd trexio-2.6.1
./configure --prefix=/usr/local
make
sudo make install
sudo ldconfig
cd ..
```

*Note: If you install TREXIO to a custom location (e.g., `$HOME/.local`), you can override `CFLAGS` and `LDFLAGS` when running `make`:*
```bash
make CFLAGS="-Wall -Wextra -O2 -Isrc -I$HOME/.local/include" LDFLAGS="-L$HOME/.local/lib"
```

---

## 3. Compilation

To compile the application, simply run:

```bash
make
```

This compiles `src/main.c` and `src/mp2_hf.c` and generates the binary:
```
hf_mp2_trexio_reader
```

To clean previous build artifacts and recompile:

```bash
make clean && make
```

---

## 4. Running the Program

Run the executable by providing the path to a TREXIO HDF5 file (`.h5`):

```bash
./hf_mp2_trexio_reader tests/data/ch4.h5
```

### Example Output
```text
===========================================================
         QUANTUM CHEMISTRY MP2 ENERGY CALCULATION           
                    Made by Jaime Lorente-Martinez                            
===========================================================
 Input file               : tests/data/ch4.h5
 Occupied orbitals        : 5
 Molecular orbitals      : 34
 Virtual orbitals         : 29
-----------------------------------------------------------
 Energy components (a.u.):
   Nuclear repulsion          :       13.47203458
   One-electron term          :      -79.76539297
   Two-electron term          :       26.09468505
-----------------------------------------------------------
   Hartree-Fock energy        :      -40.19867334
   MP2 correction             :       -0.16400730
===========================================================
   TOTAL MP2 ENERGY           :      -40.36268064 a.u.
===========================================================
```

---

## 5. Running the Tests

The project includes both unit tests (isolated mathematical checks) and integration tests (validating full calculations against reference values):

```bash
make test
```

Or run tests directly from the `tests/` directory:

```bash
cd tests
make
```

---

## 6. Troubleshooting

* **`error while loading shared libraries: libtrexio.so.0`**:
  Ensure `/usr/local/lib` is in your runtime dynamic linker path:
  ```bash
  sudo ldconfig
  ```
  Or export the path in your session:
  ```bash
  export LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH
  ```


# Installation and Usage

## Prerequisites

* `gcc` and GNU `make`
* `libhdf5-dev` (required for reading `.h5` TREXIO files)
* `libtrexio` (v2.6.1 or newer)

## Installing Dependencies (Ubuntu / Debian)

```bash
sudo apt-get update
sudo apt-get install -y build-essential libhdf5-dev wget
```

If TREXIO is not installed on your system, build it from the official release:

```bash
wget https://github.com/TREX-CoE/trexio/releases/download/v2.6.1/trexio-2.6.1.tar.gz
tar -xzf trexio-2.6.1.tar.gz
cd trexio-2.6.1
./configure --prefix=/usr/local
make -j$(nproc)
sudo make install
sudo ldconfig
cd ..
```

If you install TREXIO to a custom prefix (for example `$HOME/.local`), pass the include and library paths to `make`:

```bash
make CFLAGS="-Wall -Wextra -O2 -Isrc -I$HOME/.local/include" LDFLAGS="-L$HOME/.local/lib"
```

## Compilation

```bash
make
```

This builds the `hf_mp2_trexio_reader` executable. To rebuild from scratch:

```bash
make clean && make
```

## Running the Program

Pass the path to a TREXIO `.h5` file as the first argument:

```bash
./hf_mp2_trexio_reader tests/data/ch4.h5
```

Example output:

```text
===========================================================
         MP2 ENERGY CALCULATION (by Jaime)          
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

## Running Tests

```bash
make test
```


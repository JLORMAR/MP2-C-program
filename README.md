# Closed-Shell Hartree-Fock and MP2 Energy Calculator

A modular C implementation for computing **Restricted Hartree-Fock (RHF)** and **second-order Møller–Plesset perturbation theory (MP2)** correlation energies from quantum chemistry wavefunctions stored in the **TREXIO** file format.

---

## Overview

Electronic structure calculations often require post-Hartree-Fock correlation treatments to capture dispersion and dynamic electron correlation. This project reads molecular integrals and orbital data from TREXIO files (HDF5 format) and calculates:

1. **Nuclear Repulsion Energy** ($E_{\mathrm{nn}}$)
2. **One-Electron Core Hamiltonian Energy** ($E_{\mathrm{1e}}$)
3. **Two-Electron Coulomb and Exchange Energy** ($E_{\mathrm{2e}}$)
4. **Total Hartree-Fock Energy** ($E_{\mathrm{HF}} = E_{\mathrm{nn}} + E_{\mathrm{1e}} + E_{\mathrm{2e}}$)
5. **MP2 Correlation Energy** ($E_{\mathrm{MP2}}$)
6. **Total MP2 Energy** ($E_{\mathrm{total}} = E_{\mathrm{HF}} + E_{\mathrm{MP2}}$)

---

## Directory Structure

```text
.
├── AUTHORS                  
├── LICENSE                  # Project license (MIT)
├── Makefile                 # Main build script for compilation and testing
├── README.md                # Project documentation and results summary
├── INSTALL.md                # Compilation, dependencies, and execution guide
├── doc/                     # Detailed theoretical and implementation docs
│   └── theory.md            # Mathematical formulation and algorithm details
├── src/                     # C source code (intact, untouched)
│   ├── main.c               # Entry point, TREXIO I/O, tensor unpacking
│   ├── mp2_hf.c             # Energy calculation routines & summary printing
│   └── mp2_hf.h             # Function prototypes and data structures
├── tests/                   # Test suite
│   ├── Makefile             # Test runner build script
│   ├── README.md            # Testing documentation
│   ├── unit/                # Unit tests for core mathematical functions
│   │   └── test_mp2_math.c  # Isolated unit test runner
│   ├── integration/         # Integration test scripts
│   │   └── test_executable.sh # End-to-end integration test runner
│   ├── reference/           # Expected reference energies
│   └── data/                # TREXIO HDF5 test datasets (.h5)
└── trexio-2.6.1/            # TREXIO library source package
```

---

## Theory and Equations

For a closed-shell system with $N_{\mathrm{occ}} = n_{\mathrm{up}}$ occupied molecular orbitals and $N_{\mathrm{mo}}$ total molecular orbitals:

### 1. One-Electron Energy
$$E_{\mathrm{1e}} = 2 \sum_{i=1}^{n_{\mathrm{up}}} h_{ii}$$
where $h_{ii}$ are the diagonal matrix elements of the core Hamiltonian in the molecular orbital basis.

### 2. Two-Electron Energy
$$E_{\mathrm{2e}} = \sum_{i=1}^{n_{\mathrm{up}}} \sum_{j=1}^{n_{\mathrm{up}}} \left[ 2 (ii|jj) - (ij|ji) \right]$$
using electron repulsion integrals (ERIs) in Mulliken notation $(ij|kl) \equiv \langle ik | jl \rangle$.

### 3. Hartree-Fock Total Energy
$$E_{\mathrm{HF}} = E_{\mathrm{nn}} + E_{\mathrm{1e}} + E_{\mathrm{2e}}$$

### 4. MP2 Correlation Energy
$$E_{\mathrm{MP2}} = \sum_{i,j}^{\mathrm{occ}} \sum_{a,b}^{\mathrm{virt}} \frac{(ia|jb) \left[ 2(ia|jb) - (ib|ja) \right]}{\epsilon_i + \epsilon_j - \epsilon_a - \epsilon_b}$$
where $i, j$ run over occupied orbitals ($0 \le i, j < n_{\mathrm{up}}$), $a, b$ run over virtual orbitals ($n_{\mathrm{up}} \le a, b < N_{\mathrm{mo}}$), and $\epsilon_p$ are canonical Hartree-Fock orbital energies.

---

## Quick Start

### Build
```bash
make
```
This generates the executable `hf_mp2_trexio_reader`.

### Run
```bash
./hf_mp2_trexio_reader tests/data/ch4.h5
```

### Run Tests
```bash
make test
```
Runs both unit tests (verifying mathematical components on small analytic matrices) and integration tests (verifying all 6 benchmark molecules).

---

## Benchmark Results

The implementation has been verified against reference quantum chemistry values:

| Molecule | Formula | Occupied ($n_{\mathrm{up}}$) | MOs ($N$) | Calculated $E_{\mathrm{HF}}$ (a.u.) | Expected $E_{\mathrm{HF}}$ (a.u.) | Calculated $E_{\mathrm{MP2}}$ (a.u.) | Expected $E_{\mathrm{MP2}}$ (a.u.) | Status |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| Methane | $\mathrm{CH_4}$ | 5 | 34 | -40.19867334 | -40.19867 | -40.36268064 | -40.362681 | **PASS** |
| Water | $\mathrm{H_2O}$ | 5 | 24 | -76.02679871 | -76.02679 | -76.23075868 | -76.230759 | **PASS** |
| Acetylene | $\mathrm{C_2H_2}$ | 7 | 38 | -76.82577840 | -76.82577 | -77.08587283 | -77.085873 | **PASS** |
| Hydrogen cyanide | $\mathrm{HCN}$ | 7 | 33 | -92.88294670 | -92.88295 | -93.17222203 | -93.172222 | **PASS** |
| Methanol | $\mathrm{H_3COH}$ | 9 | 48 | -115.04841582 | -115.04842 | -115.39150715 | -115.391507 | **PASS** |
| Carbon dioxide | $\mathrm{CO_2}$ | 11 | 42 | -187.65071088 | -187.65071 | -188.13938549 | -188.139385 | **PASS** |

---

## Contributors

* **Jaime Lorente-Martinez**

---

## Acknowledgements and References

### Course Context & Acknowledgements
This project was developed as part of the **Applied Computational Tools (ACT)** intensive course in the **Master in Theoretical Chemistry and Computational Modelling (MSc TCCM)** (September 2026):

* **Course**: *Compilation, C and HPC* (ACT Intensive Course, MSc TCCM)
* **Instructor**: Dr. Anthony Scemama
* **Institution**: Laboratoire de Chimie et Physique Quantiques (LCPQ), Université de Toulouse / CNRS
* Special thanks to Dr. Anthony Scemama for providing the course lectures, project guidelines, and molecular benchmark datasets.

### Scientific References
1. **TREXIO Library**:
   > Posenitskiy, E., Chilkuri, V. G., Ammar, A., Hapka, M., Pernal, K., Shinde, R., Landinez Borda, E. J., Filippi, C., Nakano, K., Kohulák, O., Sorella, S., de Oliveira Castro, P., Jalby, W., López Ríos, P., Alavi, A., & Scemama, A. (2023).  
   > *TREXIO: A file format and library for quantum chemistry.*  
   > **The Journal of Chemical Physics**, 158(17), 174801. DOI: [10.1063/5.0148161](https://doi.org/10.1063/5.0148161)

2. **Electronic Structure Theory (Hartree-Fock & MP2)**:
   > Szabo, A., & Ostlund, N. S. (1996).  
   > *Modern Quantum Chemistry: Introduction to Advanced Electronic Structure Theory.* Dover Publications.

---

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.


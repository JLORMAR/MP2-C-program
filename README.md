# Closed-Shell Hartree-Fock and MP2 Energy Calculator

A C program that reads molecular integrals from [TREXIO](https://trex-coe.github.io/trexio/) HDF5 files and computes closed-shell Restricted Hartree-Fock (RHF) and second-order Møller–Plesset (MP2) energies.

## Directory Structure

```text
.
├── AUTHORS                  # Project author
├── INSTALL.md               # Dependencies, build, and usage instructions
├── LICENSE                  # MIT License
├── Makefile                 # Build and test targets
├── README.md                # Project overview and benchmark results
├── doc/
│   └── theory.md            # Equations, ERI symmetry, and complexity notes
├── src/
│   ├── main.c               # CLI entry point, TREXIO I/O, ERI unpacking
│   ├── mp2_hf.c             # HF and MP2 energy routines, summary output
│   └── mp2_hf.h             # Structs and function declarations
└── tests/
    ├── Makefile             # Unit and integration test targets
    ├── README.md            # Test suite notes
    ├── data/                # Benchmark TREXIO files (.h5)
    ├── integration/
    │   └── test_executable.sh
    ├── reference/           # Expected total MP2 energies
    └── unit/
        └── test_mp2_math.c
```

## Quick Start

See [INSTALL.md](INSTALL.md) for dependency setup (including TREXIO).

```bash
# Compile
make

# Run on a TREXIO file
./hf_mp2_trexio_reader tests/data/ch4.h5

# Run unit and integration tests
make test
```

## Benchmark Results

Energies (in Hartree, $E_{\mathrm{h}}$) verified against reference values (tolerance $10^{-6}\ E_{\mathrm{h}}$):

| Molecule | $n_{\mathrm{occ}}$ | $N_{\mathrm{MO}}$ | $E_{\mathrm{HF}}$ (calc) | $E_{\mathrm{HF}}$ (ref) | $E_{\mathrm{MP2}}$ (calc) | $E_{\mathrm{MP2}}$ (ref) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| $\mathrm{CH_4}$ | 5 | 34 | -40.19867334 | -40.19867 | -40.36268064 | -40.362681 |
| $\mathrm{H_2O}$ | 5 | 24 | -76.02679871 | -76.02679 | -76.23075868 | -76.230759 |
| $\mathrm{C_2H_2}$ | 7 | 38 | -76.82577840 | -76.82577 | -77.08587283 | -77.085873 |
| $\mathrm{HCN}$ | 7 | 33 | -92.88294670 | -92.88295 | -93.17222203 | -93.172222 |
| $\mathrm{H_3COH}$ | 9 | 48 | -115.04841582 | -115.04842 | -115.39150715 | -115.391507 |
| $\mathrm{CO_2}$ | 11 | 42 | -187.65071088 | -187.65071 | -188.13938549 | -188.139385 |

The mathematical formulation and implementation details are documented in [doc/theory.md](doc/theory.md).

## Author & Context

* **Author**: Jaime Lorente-Martinez
* **Course**: *Compilation, C and HPC* — ACT Intensive Course, MSc in Theoretical Chemistry and Computational Modelling (TCCM), September 2026
* **Instructor**: Dr. Anthony Scemama (Laboratoire de Chimie et Physique Quantiques, Université de Toulouse / CNRS)

## References

1. Posenitskiy, E. et al. (2023). *TREXIO: A file format and library for quantum chemistry*. J. Chem. Phys., 158(17), 174801. https://doi.org/10.1063/5.0148161
2. Szabo, A., & Ostlund, N. S. (1996). *Modern Quantum Chemistry: Introduction to Advanced Electronic Structure Theory*. Dover Publications.

## License

MIT License — see [LICENSE](LICENSE).

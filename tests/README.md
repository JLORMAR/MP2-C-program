# MP2 Energy Calculator Test Suite

This directory contains the testing infrastructure for the MP2/Hartree-Fock energy calculator. The suite is divided into isolated mathematical checks and end-to-end execution validation.

## Layout

*   **`unit/`**: Fast, isolated C tests that verify the core quantum chemistry math (e.g., `get_1elec_hf`, `get_mp2_corr`) using hardcoded dummy arrays, bypassing file I/O.
*   **`integration/`**: End-to-end bash scripts that run the compiled executable against TREXIO example files and verify the calculated energies.
*   **`reference/`**: Text files containing the analytically expected Hartree-Fock and MP2 energies for accurate comparison.

## Test Data (Fixtures)

The integration procedure automatically iterates over the complete dataset provided for this exercise. The tests dynamically pull the TREXIO files from the root `data/` directory, evaluating the program against:

*   `c2h2.h5`
*   `ch4.h5`
*   `co2.h5`
*   `h2o.h5`
*   `h3coh.h5`
*   `hcn.h5`

*(Note: The `data/README.org` provided with the dataset has been transformed into individual X.expected files, to the reference directory).*

## Running the Tests

To compile and run the complete suite (both unit and integration tests), execute the following command from the repository root:

```bash
make test
```

To run only the integration tests across the .h5 files in the data/ directory:

```bash
./tests/integration/test_executable.sh
```
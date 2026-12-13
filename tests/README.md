# Test Suite

## Structure

* `unit/test_mp2_math.c`: Unit tests for `get_1elec_hf`, `get_2elec_hf`, and `get_mp2_corr` using small analytical matrices (no file I/O).
* `integration/test_executable.sh`: Runs `hf_mp2_trexio_reader` on CLI error cases and on every `.h5` file in `tests/data/`, comparing the total MP2 energy against `tests/reference/*.expected` (tolerance $10^{-6}\ E_{\mathrm{h}}$).
* `data/`: Benchmark TREXIO files (`c2h2.h5`, `ch4.h5`, `co2.h5`, `h2o.h5`, `h3coh.h5`, `hcn.h5`).
* `reference/`: Expected total MP2 energies for each benchmark molecule.

## Running the Tests

From the repository root:

```bash
make test
```

Or run unit / integration tests individually from `tests/`:

```bash
make -C tests unit
make -C tests integration
```

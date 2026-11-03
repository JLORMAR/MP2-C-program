# Technical and Theoretical Documentation

This document provides a comprehensive technical reference for the Hartree-Fock and second-order Møller–Plesset perturbation theory (MP2) program.

---

## 1. Physical Model and Mathematical Formulations

### 1.1 Closed-Shell Hartree-Fock (RHF)
For a closed-shell system with $N$ electrons occupying $n = N/2$ spatial molecular orbitals, the total electronic ground-state energy within the BO approximation is:

$$E_{\mathrm{total}} = E_{\mathrm{nn}} + E_{\mathrm{elec}}$$

Where:
* $E_{\mathrm{nn}}$ is the classical Coulomb repulsion energy between nuclei:
  $$E_{\mathrm{nn}} = \sum_{A < B} \frac{Z_A Z_B}{R_{AB}}$$
* $E_{\mathrm{elec}} = E_{\mathrm{1e}} + E_{\mathrm{2e}}$ is the electronic energy.

#### One-Electron Core Energy
The one-electron term accounts for electron kinetic energy and electron-nuclear attraction:
$$E_{\mathrm{1e}} = 2 \sum_{i=1}^{n} h_{ii}$$
where $h_{ii} = \langle \phi_i | \hat{h}_{\mathrm{core}} | \phi_i \rangle$ are the diagonal elements of the core Hamiltonian matrix in the MO basis.

#### Two-Electron Coulomb and Exchange energy
## Two-Electron Coulomb and Exchange Energy

The two-electron energy accounts for inter-electronic Coulomb repulsion and quantum exchange:

$$
E_{2e} = \sum_{i=1}^{n} \sum_{j=1}^{n} \left[ 2(ii|jj) - (ij|ji) \right]
$$

Here, $(ij|kl)$ denotes two-electron repulsion integrals (ERIs) in chemist's notation:

$$
(ij|kl) = \iint \phi_i^*(\mathbf{r}_1) \phi_j(\mathbf{r}_1) \frac{1}{|\mathbf{r}_1 - \mathbf{r}_2|} \phi_k^*(\mathbf{r}_2) \phi_l(\mathbf{r}_2) \, d\mathbf{r}_1 d\mathbf{r}_2
$$

The Coulomb integral $J_{ij} = (ii|jj)$ represents classical electrostatic interaction, while the exchange integral $K_{ij} = (ij|ji)$ arises from the Pauli exclusion principle (antisymmetry of the Slater determinant).

---

### 1.2 Møller–Plesset Second-Order Perturbation theory (MP2)
Hartree-Fock is a mean-field theory that neglects instantaneous electron correlation. Møller–Plesset perturbation theory partitions the electronic Hamiltonian as $\hat{H} = \hat{H}_0 + \hat{V}$, where $\hat{H}_0$ is the sum of Fock operators and $\hat{V}$ is the fluctuation potential.

The leading non-vanishing correlation correction occurs at second order ($E_{\mathrm{MP2}}^{(2)}$):
$$E_{\mathrm{MP2}} = \sum_{i, j \in \mathrm{occ}} \sum_{a, b \in \mathrm{virt}} \frac{(ia|jb) \left[ 2(ia|jb) - (ib|ja) \right]}{\epsilon_i + \epsilon_j - \epsilon_a - \epsilon_b}$$
Where:
* $i, j \in \{0, 1, \dots, n-1\}$ label occupied MOs.
* $a, b \in \{n, n+1, \dots, N_{\mathrm{mo}}-1\}$ label virtual MOs.
* $\epsilon_p$ is the orbital energy of the $p$-th MO.
* The denominator $\Delta_{ij}^{ab} = \epsilon_i + \epsilon_j - \epsilon_a - \epsilon_b$ is strictly negative for ground-state stable configurations, ensuring $E_{\mathrm{MP2}} < 0$.

---

## 2. Integral Symmetry and Storage

Two-electron repulsion integrals for real-valued molecular orbitals possess an **8-fold permutational symmetry**:
1. $(ij|kl) = (ji|kl)$ (particle 1 orbital permutation)
2. $(ij|kl) = (ij|lk)$ (particle 2 orbital permutation)
3. $(ij|kl) = (ji|lk)$
4. $(ij|kl) = (kl|ij)$ (particle 1 and particle 2 exchange)
5. $(ij|kl) = (lk|ij)$
6. $(ij|kl) = (kl|ji)$
7. $(ij|kl) = (lk|ji)$

In the TREXIO file format, only unique non-zero integrals are stored in a sparse coordinate format (`index[4 * n]` and `value[n]`).

When reading from TREXIO, each unique integral is unpacked into the 4D array by populating all 8 symmetrical permutations:
```c
set_eri(eri, mo_num, i, j, k, l, val);
set_eri(eri, mo_num, i, l, k, j, val);
set_eri(eri, mo_num, k, l, i, j, val);
set_eri(eri, mo_num, k, j, i, l, val);
set_eri(eri, mo_num, j, i, l, k, val);
set_eri(eri, mo_num, l, i, j, k, val);
set_eri(eri, mo_num, l, k, j, i, val);
set_eri(eri, mo_num, j, k, l, i, val);
```

The 4-dimensional tensor is flattened into a 1-dimensional row-major memory block of size $N_{\mathrm{mo}}^4 \times \text{sizeof}(\text{double})$:
$$\text{Index}(i, j, k, l) = i \cdot N^3 + j \cdot N^2 + k \cdot N + l$$

---

## 3. Computational and Memory Complexity

* **Memory Usage**:
  * 1-electron matrix: $N_{\mathrm{mo}}^2 \times 8$ bytes (e.g. 48 MOs $\approx$ 18 KB).
  * 2-electron 4D tensor: $N_{\mathrm{mo}}^4 \times 8$ bytes (e.g. 48 MOs $\approx$ 42.5 MB; 100 MOs $\approx$ 800 MB).
* **Time Complexity**:
  * Hartree-Fock 1-electron term: $O(n_{\mathrm{occ}})$
  * Hartree-Fock 2-electron term: $O(n_{\mathrm{occ}}^2)$
  * MP2 correlation energy: $O(n_{\mathrm{occ}}^2 \cdot n_{\mathrm{virt}}^2)$

---

## 4. References

1. **TREXIO Library**:  
   Posenitskiy, E., Chilkuri, V. G., Ammar, A., et al. (2023). *TREXIO: A file format and library for quantum chemistry.* *The Journal of Chemical Physics*, 158(17), 174801. DOI: [10.1063/5.0148161](https://doi.org/10.1063/5.0148161)
2. **Standard Reference for Hartree-Fock & MP2**:  
   Szabo, A., & Ostlund, N. S. (1996). *Modern Quantum Chemistry: Introduction to Advanced Electronic Structure Theory.* Dover Publications.
3. **Course Reference**:  
   Scemama, A. (2024–2026). *Compilation and C.* Applied Computational Tools (ACT), Master in Theoretical Chemistry and Computational Modelling (MSc TCCM), Laboratoire de Chimie et Physique Quantiques (LCPQ), Université de Toulouse / CNRS.


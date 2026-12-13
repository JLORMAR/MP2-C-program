# Theory and Implementation Notes

## 1. Closed-Shell Hartree-Fock (RHF)

For a closed-shell molecule with $N_{\mathrm{MO}}$ spatial molecular orbitals and $n = n_{\mathrm{up}}$ doubly occupied orbitals, the Hartree-Fock energy is:

$$E_{\mathrm{HF}} = E_{\mathrm{nn}} + E_{\mathrm{1e}} + E_{\mathrm{2e}}$$

where $E_{\mathrm{nn}}$ is the nuclear repulsion energy read directly from the TREXIO file.

### One-Electron Energy

$$E_{\mathrm{1e}} = 2 \sum_{i=0}^{n-1} h_{ii}$$

with $h_{ii} = \langle \phi_i | \hat{h}_{\mathrm{core}} | \phi_i \rangle$ the diagonal elements of the core Hamiltonian in the MO basis.

### Two-Electron Energy

TREXIO stores two-electron repulsion integrals (ERIs) in physicist's (Dirac) notation:

$$
\langle ij | kl \rangle = \iint \phi_i^{\ast}(\mathbf{r}_1)\phi_j^{\ast}(\mathbf{r}_2) \frac{1}{|\mathbf{r}_1 - \mathbf{r}_2|} \phi_k(\mathbf{r}_1)\phi_l(\mathbf{r}_2)\, d\mathbf{r}_1 d\mathbf{r}_2
$$

In this notation, the Coulomb integral is $J_{ij} = \langle ij | ij \rangle$ and the exchange integral is $K_{ij} = \langle ij | ji \rangle$, giving:

$$E_{\mathrm{2e}} = \sum_{i=0}^{n-1} \sum_{j=0}^{n-1} \left( 2 \langle ij | ij \rangle - \langle ij | ji \rangle \right)$$

## 2. Second-Order Møller–Plesset Perturbation Theory (MP2)

Using canonical HF orbital energies $\epsilon_p$, the closed-shell MP2 correlation energy is:

$$E_{\mathrm{MP2}}^{(2)} = \sum_{i,j=0}^{n-1} \sum_{a,b=n}^{N_{\mathrm{MO}}-1} \frac{\langle ij | ab \rangle \left( 2\langle ij | ab \rangle - \langle ij | ba \rangle \right)}{\epsilon_i + \epsilon_j - \epsilon_a - \epsilon_b}$$

The total MP2 energy is $E_{\mathrm{MP2}} = E_{\mathrm{HF}} + E_{\mathrm{MP2}}^{(2)}$.

## 3. ERI Symmetry and Memory Layout

For real molecular orbitals, $\langle ij | kl \rangle$ has 8-fold permutational symmetry:

$$\langle ij | kl \rangle = \langle il | kj \rangle = \langle kl | ij \rangle = \langle kj | il \rangle = \langle ji | lk \rangle = \langle li | jk \rangle = \langle lk | ji \rangle = \langle jk | li \rangle$$

TREXIO stores only the unique non-zero integrals in sparse format (`index` and `value`). During initialization, `main.c` unpacks each integral into all 8 symmetry-equivalent slots of a flat 4D array of size $N_{\mathrm{MO}}^4$:

$$\text{idx}(i, j, k, l) = i N_{\mathrm{MO}}^3 + j N_{\mathrm{MO}}^2 + k N_{\mathrm{MO}} + l$$

## 4. Complexity

* **Memory**: $O(N_{\mathrm{MO}}^4)$ for the unpacked ERI tensor (e.g., $\sim 42.5\ \text{MB}$ for $N_{\mathrm{MO}} = 48$ in double precision).
* **Time**: $O(n)$ for $E_{\mathrm{1e}}$, $O(n^2)$ for $E_{\mathrm{2e}}$, and $O(n^2 (N_{\mathrm{MO}} - n)^2)$ for $E_{\mathrm{MP2}}^{(2)}$.

## 5. References

1. Posenitskiy, E. et al. (2023). *TREXIO: A file format and library for quantum chemistry*. J. Chem. Phys., 158(17), 174801. https://doi.org/10.1063/5.0148161
2. Szabo, A., & Ostlund, N. S. (1996). *Modern Quantum Chemistry: Introduction to Advanced Electronic Structure Theory*. Dover Publications.
3. Scemama, A. (2026). *Compilation, C and HPC*. ACT Intensive Course, MSc TCCM, LCPQ, Université de Toulouse / CNRS.

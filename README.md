# Computational-Geometry-Simplex-Algorithm
Computes the simplex algorithm to a set of points.

For example, can tells you if a point x is contained in the convex hull of n points. 


# Simplex — Phase I (column-oriented input)

This program builds a **Phase I simplex tableau** from a text file where **each line is a column vector** of the matrix \(A\), and the **last line is the RHS vector** \(b\). It then runs simplex to decide feasibility and (if feasible) prints one solution.

---

## 1) Input file format (`file.txt`)

- **Non-empty lines only** are considered (blank lines are ignored).
- The **first n lines** are the **n columns** of \(A\).
- The **last line** is the RHS vector \(b\).
- Vectors can be written like `(1,2,3)` or `1 2 3` (commas/spaces ok).

An example can be finnd in `example.txt`


## 2) What Phase I builds internally

From input \(A \in \mathbb{R}^{m \times n}\) and \(b \in \mathbb{R}^m\), Phase I builds constraints:

- Original constraints: \(A x = b\)
- Extra constraint: \(\sum_j x_j = 1\) (adds one row of ones with RHS = 1)
- Adds one **artificial variable** per constraint (so \(m+1\) artificial vars)
- Adds the Phase I objective row so feasibility is detected by reaching objective value 0.

If Phase I optimum is 0 ⇒ **feasible** ⇒ prints one solution vector \(x\).

---

## 3) Build

Requirements: `gcc` + `make`

---

## 4) Run

In order to execute, place yourself in the src/'s parent repertory and run first the command :
    make
Then the command :
    ./simplex <path_to_file>


# Percolation: Forest Fires

This work aims to generate percolation configurations, apply the burning method to study the existence of clusters, conduct a statistical analysis based on 300 samples regarding the existence of clusters, the shortest path, the number of steps and estimate the critical probability.

<p align="center">
  <img src="figures/Forest fire.png" alt="Four percolation configurations generated for a square lattice with N=900 and different p values. The white dots represent cells with a value of 0, and the green dots represent cells with a value of 1." width="60%" />
</p>

## Model & Methodology

The simulation models two-dimensional site percolation on a square lattice of size $N = L^2$ with occupation probability $p$, with occupied sites(trees) are green and empty sites are white.

### 1. Canonical Percolation Configurations

For a given lattice dimension $N = L^2$ and fixed occupation probability $p$, each site is sampled independently using `drand48()` (which generates values in $[0, 1)$):

* If the random draw is less than $p$, the site is set to `1` (occupied / tree).
* Otherwise, the site is set to `0` (empty space).

Configurations were generated for `p = 0.10, 0.40, 0.60, 0.90`. Tree density increases with `p`.

<p align="center">
  <img src="figures/2.1.png" alt="Four percolation configurations generated for a square lattice with N=900 and different p values. The white dots represent cells with a value of 0, and the green dots represent cells with a value of 1." width="60%" />
</p>

 A `drand48()` file is included for Windows compatibility, and `lattice.h` handles lattice visualization.

 ### 2. Burning Method

 To test whether a connected path of trees spans across the system, fire is ignited along the starting boundary and allowed to propagate step by step to neighboring trees. Each cell takes one of four states:

* `0`: Empty
* `1`: Occupied / tree 
* `2`: Burning 
* `3`: Burned 

<p align="center">
  <img src="figures/diff ps.png" alt="Four percolation configurations generated for a square lattice with N=900 and different p values. Four percolation configurations generated for dimension 900 and different p values. White points
represent cells with a value of 0, green points represent cells
with a value of 1, and black points represent cells with a value of 3.." width="60%" />
</p>

At each step, currently burning cells (`2`) ignite adjacent trees (`1` $\rightarrow$ `2`) and transition to burned (`2` $\rightarrow$ `3`), continuing until no trees remain to ignite. From this evolution, the simulation extracts:

* **Percolating cluster (*agregado percolativo*):** Present when fire reaches the opposite boundary from where it started.
* **Shortest path (`tmin`):** The minimum number of steps required for fire to cross from the starting boundary to the opposite boundary (`0` when no spanning cluster occurs).
* **Number of steps (`ttotal`):** The total number of steps elapsed until all fires extinguish.

### 3. Statistical Analysis & Critical Probability

A statistical study was conducted using **300 samples** per occupation probability across $p \in [0, 1]$ in steps of `0.01`, evaluated for square lattices of size $N = L^2$ with $L \in \{5, 15, 100\}$. For each fixed $L$ and $p$, the simulation records the fraction of samples with a percolating cluster, the mean `tmin`, and the mean `ttotal` across the samples.

- **Percolating Cluster Fraction & Critical Threshold ($p_c$):** a clear relationship between $p$ and the number of samples with percolating aggregates, which makes sense because adding more "trees" increases the chance of a connected path going from one side to the other. We also see that the larger the lattice, the more abrupt the transition from few to many percolating aggregates becomes. The probability where this happens is the critical probability, $p_c$, estimated from the intersection of the three curves **$p_c \approx 0.590$**, compared to the tabulated value of **$0.593$**

<p align="center">
  <img src="figures/g_agreg.png" alt="Fraction of samples with percolating aggregates versus occupation probability p for L = 5, 15, and 100." width="60%" />
</p>

- **Shortest Crossing Path (`tmin`):** Looking at `tmin / L`, it gets closer to `1` as $p$ increases toward `1`—meaning `tmin` approaches the side length (number of rows) of the square lattice. As the lattice size gets bigger, $p$ has to be higher for a percolating aggregate to show up, so for larger $L$ values `tmin` appears at higher probabilities.

 We have two plots: **`g_tmin_todas.png`** averages over **all** samples (so at low $p$, when percolative aggregates are rare/absent and the average is still divided by all samples, it stays low, then shoots up around $p_c$ before getting close to 1 as $p$ goes to 1), while **`g_tmin_agreg.png`** averages **only** over samples that have a percolating aggregate (so it only has points once clusters form and shows more scatter for small $L$).

<p align="center">
  <img src="figures/g_tmin_todas.png" alt="Normalized mean tmin across all samples versus occupation probability p for L = 5, 15, and 100." width="48%" />
  <img src="figures/g_tmin_agreg.png" alt="Normalized mean tmin for samples with a percolating aggregate versus occupation probability p for L = 5, 15, and 100." width="48%" />
</p>

- **Total Burning Steps (`ttotal`):** As $L$ gets larger, the average total steps (`ttotal`) jumps much higher and reaches a sharp peak around the critical probability $p_c$, before dropping down at higher $p$ and approaching $L$ as $p \to 1$.

<p align="center">
  <img src="figures/g_ttotal.png" alt="Average total burning steps versus occupation probability p for L = 5, 15, and 100." width="60%" />
</p>

## Repository Files & Usage

- **`drand48.h`**: Portable pseudo-random number helper for Windows builds.
- **`queimar.cpp`**: Implements the burning algorithm and computes `tmin` and `ttotal`.
- **`estatistica.cpp`**: Runs the sampling loop across $p$ and $L$ and writes `.dat` output files.
- **`plot.cpp`**: Drives `gnuplot` to generate PNG plots from the `.dat` files.
- **`latticeview.h`**: Lattice visualization/inspection helpers.
- **`figures/`**: Images and plots referenced in the documentation.

### Running the Code
1. Compile and run `estatistica.cpp` with `queimar.cpp` to generate the `.dat` data files for each lattice size $L$.
2. Ensure `gnuplot` is installed (and update the `gnuplot` executable path in `plot.cpp` if needed for your OS/installation directory).
3. Compile and run `plot.cpp` to produce the output PNG figures.




## References

- Newman, M. E. J., & Ziff, R. M. (2000). Efficient Monte Carlo algorithm and high-precision results for percolation. *Physical Review Letters*, 85(19), 4104–4107. https://doi.org/10.1103/PhysRevLett.85.4104

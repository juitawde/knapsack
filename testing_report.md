# Testing & Benchmarking Report: Fractional vs 0/1 Resource Packing

**Project**: Case Study No. 38 — *Fractional vs 0/1 Resource Packing* (C++17)  
**Source Code**: [knapsack.cpp](file:///Users/juitawde/dsa-major/knapsack.cpp) | **Graph Script**: [generate_graphs.py](file:///Users/juitawde/dsa-major/generate_graphs.py)  
**CSV Data**: [functional_test_results.csv](file:///Users/juitawde/dsa-major/functional_test_results.csv), [benchmark_results.csv](file:///Users/juitawde/dsa-major/benchmark_results.csv)

---

## 1. Introduction and Testing Objectives

This report documents the functional verification and performance benchmarking of three resource-packing algorithms implemented in C++17:
1. **Fractional Knapsack (Greedy)** — sorts items by descending $v_i / w_i$ ratio and allows fractional selection of the final item.
2. **0/1 Knapsack (Greedy Baseline)** — sorts items by descending $v_i / w_i$ ratio and selects whole items only (comparison baseline).
3. **0/1 Knapsack (Dynamic Programming)** — computes the exact 0/1 optimum using a 2D `dp[n+1][W+1]` table with item reconstruction.

**Objectives**:
- Verify correctness of all three algorithms across 12 canonical, boundary, tie-breaking, and counterexample test cases.
- Measure average execution time across five scaling configurations (`B01`–`B05`) using `std::chrono::high_resolution_clock`.
- Visualize value comparisons, runtime scaling, and theoretical space complexity using Python and Matplotlib.

---

## 2. Functional Testing Methodology

- **Input Isolation**: Each test case constructs a `vector<Item>` and passes fresh copies (`itemsFrac`, `itemsG01`, `itemsDP`) to the three algorithms so sorting in Greedy never mutates inputs for DP.
- **Floating-Point Comparison**: Fractional outputs are compared against expected values using a tolerance of $\epsilon = 0.01$ (`fabs(actual - expected) <= 0.01`).
- **Deterministic Tie-Breaking**: `compareRatio` uses exact 128-bit integer cross-multiplication (`v_a * w_b > v_b * w_a`) and breaks equal-ratio ties lexicographically by item name (`a.name < b.name`).
- **Zero-Value & Empty Guards**: Division by zero is avoided because weights are strictly positive (`w_i > 0`), and `capacity <= 0` or empty resource lists return `0.00` immediately.

---

## 3. Functional Test Cases and Actual Outputs

| ID | Test Case | $W$ | Resources | Frac Greedy (Exp / Act) | 0/1 Greedy (Exp / Act) | 0/1 DP (Exp / Act) | Status |
| :--- | :--- | :---: | :--- | :---: | :---: | :---: | :---: |
| **TC01** | Greedy Counterexample | 50 | A(10,60), B(20,100), C(30,120) | 240.00 / 240.00 | 160.00 / 160.00 | 220.00 / 220.00 | **PASS** |
| **TC02** | Small Capacity | 10 | A(6,30), B(5,24), C(5,20) | 49.20 / 49.20 | 30.00 / 30.00 | 44.00 / 44.00 | **PASS** |
| **TC03** | Equal Ratios | 8 | A(4,40), B(5,50), C(3,30) | 80.00 / 80.00 | 70.00 / 70.00 | 80.00 / 80.00 | **PASS** |
| **TC04** | Zero Capacity | 0 | A(2,20), B(3,30) | 0.00 / 0.00 | 0.00 / 0.00 | 0.00 / 0.00 | **PASS** |
| **TC05** | No Resources | 10 | No resources | 0.00 / 0.00 | 0.00 / 0.00 | 0.00 / 0.00 | **PASS** |
| **TC06** | All Resources Too Heavy | 10 | A(12,100), B(15,120) | 83.33 / 83.33 | 0.00 / 0.00 | 0.00 / 0.00 | **PASS** |
| **TC07** | Zero-Value Resources | 10 | A(5,0), B(4,0) | 0.00 / 0.00 | 0.00 / 0.00 | 0.00 / 0.00 | **PASS** |
| **TC08** | Equal Weights | 10 | A(5,10), B(5,10) | 20.00 / 20.00 | 20.00 / 20.00 | 20.00 / 20.00 | **PASS** |
| **TC09** | Different Ratios | 7 | A(3,5), B(4,6), C(5,10) | 13.33 / 13.33 | 10.00 / 10.00 | 11.00 / 11.00 | **PASS** |
| **TC10** | Multiple Combinations | 10 | A(2,12), B(3,14), C(5,25), D(6,30) | 52.00 / 52.00 | 51.00 / 51.00 | 51.00 / 51.00 | **PASS** |
| **TC11** | Larger Resource Weights | 12 | A(7,42), B(6,40), C(5,30) | 76.00 / 76.00 | 70.00 / 70.00 | 72.00 / 72.00 | **PASS** |
| **TC12** | Exact Capacity Fit | 15 | A(5,30), B(10,70), C(8,50) | 101.25 / 101.25 | 100.00 / 100.00 | 100.00 / 100.00 | **PASS** |

*Note on TC03*: Because all three items have ratio $10.0$, lexicographical tie-breaking (`a.name < b.name`) places `A(4,40)` before `B(5,50)` and `C(3,30)`, causing 0/1 Greedy to pick `A + C = 70`, while 0/1 DP picks `B + C = 80`.

---

## 4. Functional Testing Summary

- **Total Test Cases**: 12  
- **Passed**: 12  
- **Failed**: 0  
- **CSV Artifact**: [functional_test_results.csv](file:///Users/juitawde/dsa-major/functional_test_results.csv)

---

## 5. Performance Benchmarking Methodology

- **Deterministic Datasets**: Generated using `std::mt19937` with fixed base seed `20260438u + idx`, integer weights in $[1, 50]$, and integer values in $[10, 500]$.
- **Identical Inputs**: Within each benchmark configuration, all three algorithms run on copies of the exact same generated dataset.
- **Timing Isolation**: Measured with `std::chrono::high_resolution_clock` in microseconds (`µs`). Dataset generation, CSV file writing, and console printing are completely excluded from timing.
- **Repetitions**: Each configuration (`B01`–`B05`) is executed for **30 trials**, and the arithmetic mean is recorded. A `volatile double sink` accumulates return values to prevent dead-code elimination under `-O2`.

---

## 6. Benchmark Configurations and Measured Results

| Benchmark ID | Resources ($n$) | Capacity ($W$) | Fractional Greedy (µs) | 0/1 Greedy (µs) | 0/1 DP (µs) |
| :---: | :---: | :---: | :---: | :---: | :---: |
| **B01** | 10 | 100 | 1.464 | 0.549 | 2.660 |
| **B02** | 50 | 500 | 2.783 | 2.283 | 35.196 |
| **B03** | 100 | 1000 | 4.556 | 3.215 | 85.003 |
| **B04** | 200 | 2000 | 5.015 | 4.428 | 196.045 |
| **B05** | 500 | 5000 | 15.128 | 11.596 | 1395.258 |

*CSV Artifact*: [benchmark_results.csv](file:///Users/juitawde/dsa-major/benchmark_results.csv)

---

## 7. Graphs and Interpretations

### Graph 1: Three-Algorithm Result Comparison
![Three-Algorithm Result Comparison](file:///Users/juitawde/dsa-major/graphs/algorithm_result_comparison.png)

**Interpretation**: Fractional Greedy consistently achieves the highest (or tied-highest) total value because partial selection eliminates unused capacity. 0/1 DP always meets or exceeds 0/1 Greedy.

### Graph 2: 0/1 Greedy vs Dynamic Programming
![0/1 Greedy vs Dynamic Programming](file:///Users/juitawde/dsa-major/graphs/greedy_vs_dp_comparison.png)

**Interpretation**: Highlighted regions (`TC01` +60, `TC02` +14, `TC03` +10, `TC09` +1, `TC11` +2) prove that ratio-based Greedy is suboptimal for indivisible items in 5 of the 12 cases.

### Graph 3: Execution Time Comparison
![Execution Time Comparison](file:///Users/juitawde/dsa-major/graphs/execution_time_comparison.png)

**Interpretation**: Both Greedy algorithms grow near-linearly in $n \log n$ (`1.5 µs` to `15.1 µs`), whereas 0/1 DP grows quadratically in this sweep because $W = 10n$ makes $O(nW) = O(10n^2)$ (`2.7 µs` to `1395.3 µs`).

### Graph 4: Theoretical Auxiliary Space-Complexity Comparison
![Theoretical Auxiliary Space-Complexity Comparison](file:///Users/juitawde/dsa-major/graphs/memory_usage_comparison.png)

**Interpretation**: Because C++ standard library containers do not expose isolated per-call heap RSS without a custom allocator, Graph 4 presents the exact theoretical auxiliary memory footprint: $O(n)$ (`40n` bytes for `vector<Item>` copy) vs $O(nW)$ (`8(n+1)(W+1)` bytes for the 2D `long long` DP table, reaching `19.12 MB` at `B05`).

---

## 8. Algorithm Time and Space Complexity Analysis

| Algorithm | Time Complexity | Auxiliary Space | Implementation Factors |
| :--- | :--- | :--- | :--- |
| **Fractional Greedy** | $O(n \log n)$ | $O(n)$ | Passes `items` by value (copy), sorts with `std::sort`, single linear scan, string formatting for partial %. |
| **0/1 Greedy Baseline** | $O(n \log n)$ | $O(n)$ | Passes `items` by value (copy), sorts with `std::sort`, single linear scan without fraction math. |
| **0/1 DP (2D Table)** | $O(nW)$ | $O(nW)$ | Allocates `(n+1) x (W+1)` `long long` matrix, fills all cells, and backtracks `n` steps to reconstruct items. |

---

## 9. Observations and Comparison of All Three Algorithms

1. **Optimality**: Fractional Greedy is provably optimal for divisible items; 0/1 DP is provably optimal for indivisible items; 0/1 Greedy is a fast heuristic that fails whenever high-ratio items leave unusable capacity gaps.
2. **Speed**: At `B05` ($n=500, W=5000$), Fractional Greedy (`15.128 µs`) is **92x faster** than 0/1 DP (`1395.258 µs`).
3. **Memory**: 0/1 DP's 2D table grows rapidly with $n \times W$ (`19.12 MB` at `B05`), whereas Greedy requires only `19.5 KB` for $n=500$.

---

## 10. Limitations

- **Clock Resolution & Noise for Fast Runs**: At `B01` ($n=10$), execution times are under `3 µs`, where CPU cache warm-up, OS scheduling jitter, and `high_resolution_clock` overhead are noticeable relative to the workload.
- **Pseudo-Polynomial $W$ Dependence**: 0/1 DP becomes slow and memory-intensive if $W$ is very large (guarded at $5 \times 10^7$ cells in `knapsack.cpp`).
- **Memory Measurement**: Actual per-function heap allocation was not measured at runtime; theoretical byte counts from the exact C++ types (`sizeof(Item)` and `sizeof(long long)`) were plotted instead.

---

## 11. Final Conclusion

- **Use Fractional Greedy** ($O(n \log n)$) whenever field resources are divisible (e.g., fuel, water, bulk rations): it is optimal, simple, and scales effortlessly.
- **Use 0/1 Dynamic Programming** ($O(nW)$) whenever equipment is indivisible and capacity $W$ is bounded: it guarantees the exact optimal selection and avoids the significant value losses observed in 0/1 Greedy (`TC01`, `TC02`, `TC03`, `TC09`, `TC11`).

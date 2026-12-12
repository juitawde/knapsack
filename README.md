# Case Study 38: Performance Comparison of Fractional and 0/1 Knapsack Algorithms

---

## 1. Project Overview

This project implements and compares three approaches to the **Knapsack Problem** using C++:

1. Fractional Knapsack using Greedy Algorithm
2. 0/1 Knapsack using Greedy Algorithm
3. 0/1 Knapsack using Dynamic Programming

The objective is to maximize the total value of selected resources without exceeding the available carrying capacity.

The project compares the algorithms based on:

- Total value obtained
- Execution time
- Time and space complexity
- Correctness across different test cases
- Performance as the input size increases

It also includes functional testing, automated benchmarking, CSV result generation, and graphical analysis.

## 2. Problem Statement

Consider a field team that must carry essential resources during an operation. Each resource has:

- A weight
- A value representing its benefit
- A limited total carrying capacity

The challenge is to select resources that maximize the total benefit without exceeding the weight capacity.

For example:

| Resource | Weight | Value | Value/Weight |
|---|---:|---:|---:|
| A | 10 kg | 60 | 6 |
| B | 20 kg | 100 | 5 |
| C | 30 kg | 120 | 4 |

**Knapsack capacity = 50 kg**

Different algorithms may produce different selections and total values depending on whether resources can be divided.

## 3. Algorithms Implemented

### A. Fractional Knapsack – Greedy Algorithm

In Fractional Knapsack, resources can be divided into smaller portions.

**Working:**

1. Calculate the value-to-weight ratio of every item.
2. Sort items in descending order of this ratio.
3. Select the highest-ratio items first.
4. If an entire item does not fit, take the fraction that fills the remaining capacity.

**Key point:** The algorithm can take a fraction of an item.

**Time Complexity:** O(n log n)  
**Space Complexity:** O(n) in this implementation.

### B. 0/1 Knapsack – Greedy Algorithm

In 0/1 Knapsack, resources cannot be divided.

An item must either be selected completely or rejected.

**Working:**

1. Calculate the value-to-weight ratio.
2. Sort items in descending order of the ratio.
3. Select an entire item if it fits.
4. Skip the item if it exceeds the remaining capacity.
5. Continue until all items have been considered.

**Limitation:** Greedy makes locally beneficial decisions but does not guarantee the globally optimal solution.

**Time Complexity:** O(n log n)  
**Space Complexity:** O(n) in this implementation.

### C. 0/1 Knapsack – Dynamic Programming

Dynamic Programming finds the optimal solution by considering two possibilities for each item:

- Exclude the current item.
- Include the current item, if it fits.

The algorithm stores intermediate results in a two-dimensional DP table to avoid recalculating subproblems.

**DP State:**

`dp[i][w]` represents the maximum value achievable using the first `i` items with a capacity of `w`.

**Recurrence Relation:**

If the current item is too heavy:

```cpp
dp[i][w] = dp[i - 1][w];
```

Otherwise:

```cpp
dp[i][w] = max(
    dp[i - 1][w],
    value + dp[i - 1][w - weight]
);
```

**Time Complexity:** O(nW)  
**Space Complexity:** O(nW)

Here, `n` represents the number of items and `W` represents the knapsack capacity.

---

## 4. Sample Execution

**Input:**

Knapsack Capacity = 50 kg

| Item | Weight | Value |
|---|---:|---:|
| A | 10 kg | 60 |
| B | 20 kg | 100 |
| C | 30 kg | 120 |

**Expected comparison:**

| Algorithm | Selected Items | Weight Used | Total Value |
|---|---|---:|---:|
| Fractional Greedy | A + B + ⅔ C | 50 kg | 240 |
| 0/1 Greedy | A + B | 30 kg | 160 |
| 0/1 Dynamic Programming | B + C | 50 kg | 220 |

### Result Explanation

- Fractional Greedy achieves 240 because it can take two-thirds of item C.
- 0/1 Greedy achieves 160 because it selects A and B, then cannot fit C.
- Dynamic Programming achieves 220 by selecting B and C.

This example demonstrates why the Greedy approach does not always produce the optimal result for the 0/1 Knapsack Problem.

<img width="1008" height="709" alt="Screenshot 2026-12-12 at 9 40 29 AM" src="https://github.com/user-attachments/assets/5f2e4fe3-b735-405f-bb84-42948ebf87d1" />


**Note:** Fractional Knapsack and 0/1 Knapsack have different selection rules. Their results should be interpreted according to their respective problem constraints.

---

## 4. Graphs:

<img width="3900" height="1800" alt="algorithm_result_comparison" src="https://github.com/user-attachments/assets/430a8b55-d336-4206-ae51-6ee93d72f61f" />

<img width="3000" height="1800" alt="execution_time_comparison" src="https://github.com/user-attachments/assets/410e0016-2c23-4b81-abe0-dc8000e1233d" />

<img width="3900" height="1800" alt="greedy_vs_dp_comparison" src="https://github.com/user-attachments/assets/89012487-87c2-4dbf-9970-4e0aa3ea8100" />

<img width="3150" height="1800" alt="memory_usage_comparison" src="https://github.com/user-attachments/assets/ca996a0d-d7f0-4dbd-afd5-f745a36b3073" />


## 5. Dynamic Programming Table

For the sample input, the DP algorithm builds a table using the three items.

The following table displays selected capacity columns for easier understanding.

| Items Considered | 0 kg | 10 kg | 20 kg | 30 kg | 40 kg | 50 kg |
|---|---:|---:|---:|---:|---:|---:|
| None | 0 | 0 | 0 | 0 | 0 | 0 |
| A | 0 | 60 | 60 | 60 | 60 | 60 |
| A, B | 0 | 60 | 100 | 160 | 160 | 160 |
| A, B, C | 0 | 60 | 100 | 160 | 180 | **220** |

**Final Optimal Value = 220**

**Selected Items = B + C**

**Total Weight = 20 + 30 = 50 kg**

Each cell stores the best value achievable using the items considered so far and the corresponding capacity.

The actual program calculates the DP table for every integer capacity, not just the selected columns displayed above.

---

## 6. Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Algorithm implementation |
| STL | Vectors, sorting, and utility operations |
| `<chrono>` | Measuring execution time |
| `<random>` | Generating benchmark datasets |
| `<fstream>` | Writing benchmark results to CSV |
| Python | Generating performance graphs |
| Matplotlib | Data visualization |

---

## 7. Project Structure

The project contains the following major files:

```text
Knapsack-Case-Study/
│
├── knapsack.cpp
│
├── ALGORITHM_DESIGN.md
├── FINAL_REPORT.md
├── testing_report.md
│
├── functional_test_results.csv
├── benchmark_results.csv
│
├── generate_graphs.py
│
├── algorithm_result_comparison.png
├── greedy_vs_dp_comparison.png
├── execution_time_comparison.png
├── memory_usage_comparison.png
│
├── PRESENTATION.pdf
│
└── README.md
```

**Main file:** `knapsack.cpp`

This file contains the implementations of all three algorithms, interactive execution, functional testing, and benchmarking.

---

## 8. How to Run the Project

### Prerequisites

- C++ compiler (GCC or Clang)
- C++17 support
- Python 3 (only if regenerating the graphs)
- Matplotlib (for graph generation)

### Step 1: Clone the Repository

```bash
git clone <YOUR_GITHUB_REPOSITORY_URL>
```

### Step 2: Navigate to the Project Folder

```bash
cd Knapsack-Case-Study
```

Replace the folder name with your actual repository folder name if different.

### Step 3: Compile the C++ Program

```bash
g++ -std=c++17 -O2 -o knapsack knapsack.cpp
```

### Step 4: Run the Interactive Program

```bash
./knapsack
```

The program accepts the knapsack capacity and item details from the user, then compares the results of all three algorithms.

### Step 5: Run Functional Tests

```bash
./knapsack --run-tests
```

This executes the predefined functional test cases and checks the algorithm results.

### Step 6: Run Performance Benchmarking

```bash
./knapsack --bench
```

This executes the benchmark configurations, measures the execution time of each algorithm, and generates or overwrites `benchmark_results.csv`.

---

## 9. Functional Testing

The project includes **12 functional test cases** covering normal scenarios and edge cases.

| Test ID | Test Scenario |
|---|---|
| TC01 | Greedy Counterexample |
| TC02 | Small Capacity |
| TC03 | Equal Value-to-Weight Ratios |
| TC04 | Zero Capacity |
| TC05 | No Resources |
| TC06 | All Resources Too Heavy |
| TC07 | Zero-Value Resources |
| TC08 | Equal Weights |
| TC09 | Different Value-to-Weight Ratios |
| TC10 | Multiple Combinations |
| TC11 | Larger Resource Weights |
| TC12 | Exact Capacity Fit |

These tests help verify that the algorithms handle different input conditions correctly.

---

## 10. Performance Benchmarking

The project includes an automated benchmark to compare the execution time of all three algorithms.

### Benchmark Configuration

Five input configurations are used:

| Configuration | Number of Items (n) | Capacity (W) |
|---|---:|---:|
| B01 | 10 | 100 |
| B02 | 50 | 500 |
| B03 | 100 | 1,000 |
| B04 | 200 | 2,000 |
| B05 | 500 | 5,000 |

**Benchmark methodology:**

- Datasets are generated using C++ random number generation.
- A fixed base seed makes the generated datasets reproducible.
- Each configuration uses the same dataset for all three algorithms.
- Each algorithm is executed 30 times per configuration.
- Average execution time is calculated.
- Dataset generation is excluded from the measured algorithm execution time.

Total benchmark executions:

`5 configurations × 3 algorithms × 30 trials = 450 executions`

### Benchmark Results

Average execution time in microseconds (µs):

| Configuration | Fractional Greedy | 0/1 Greedy | 0/1 DP |
|---|---:|---:|---:|
| B01 | 2.679 | 1.993 | 15.189 |
| B02 | 12.506 | 11.274 | 330.032 |
| B03 | 25.717 | 24.317 | 1,298.164 |
| B04 | 57.831 | 54.811 | 5,141.106 |
| B05 | 160.727 | 153.644 | 31,713.631 |

**Observations:**

1. Both Greedy algorithms have relatively low execution times.
2. 0/1 Greedy is the fastest in these benchmark configurations.
3. Dynamic Programming takes longer because it fills a two-dimensional table.
4. As the number of items and capacity increase, the execution time of DP increases significantly.

**Important:** Benchmark timings may vary between runs due to system load and execution environment, even when the generated datasets remain the same.

---

## 11. Graphical Analysis

The project includes four graphs to visualize the results.

### 1. Algorithm Result Comparison

`algorithm_result_comparison.png`

Compares the total values obtained by Fractional Greedy, 0/1 Greedy, and 0/1 Dynamic Programming across the functional test cases.

### 2. Greedy vs Dynamic Programming

`greedy_vs_dp_comparison.png`

Highlights the difference between the two 0/1 approaches and shows cases where Dynamic Programming finds a better combination.

### 3. Execution Time Comparison

`execution_time_comparison.png`

Shows how the average execution time changes as the input size increases.

### 4. Memory Usage Comparison

`memory_usage_comparison.png`

Illustrates the theoretical memory usage trends of the algorithms. These are estimates rather than direct measurements of actual runtime memory consumption.

---

## 12. Time and Space Complexity

| Algorithm | Time Complexity | Space Complexity |
|---|---|---|
| Fractional Greedy | O(n log n) | O(n) |
| 0/1 Greedy | O(n log n) | O(n) |
| 0/1 Dynamic Programming | O(nW) | O(nW) |

Where:

- `n` = Number of items
- `W` = Knapsack capacity

**Why is Dynamic Programming pseudo-polynomial?**

Its complexity depends on the numerical value of the capacity `W`, not just the number of items. Therefore, O(nW) is considered pseudo-polynomial rather than polynomial in the input's bit length.

---

## 13. Advantages

- Implements three approaches to the Knapsack Problem.
- Demonstrates the difference between Greedy and Dynamic Programming.
- Shows how item divisibility changes the optimal solution.
- Includes automated functional testing.
- Includes repeatable performance benchmarking.
- Generates CSV files for result analysis.
- Provides visual comparisons through graphs.
- Accepts user-defined input through interactive execution.

## 14. Limitations

- Dynamic Programming uses O(nW) memory, which can become large for high capacities.
- The 0/1 Greedy algorithm does not guarantee an optimal result.
- Benchmark timings depend on the machine and execution environment.
- Fractional Knapsack is not suitable when resources must remain indivisible.
- The current implementation uses integer weights and capacities.

---

## 15. Real-World Applications

The Knapsack Problem is useful in several practical scenarios:

- **Resource Allocation:** Selecting resources under a limited weight or budget.
- **Cargo Loading:** Maximizing the value of goods loaded into a vehicle.
- **Budget Optimization:** Choosing projects under a fixed budget.
- **Emergency Planning:** Prioritizing essential supplies when carrying capacity is limited.
- **Investment Selection:** Selecting opportunities under a limited investment amount.

---

## 16. Conclusion

This case study compares three approaches to solving the Knapsack Problem: Fractional Greedy, 0/1 Greedy, and 0/1 Dynamic Programming.

The results demonstrate that Greedy algorithms are efficient and have lower execution times, but the 0/1 Greedy approach does not always produce the optimal solution.

Dynamic Programming requires more time and memory but guarantees the optimal solution for the 0/1 Knapsack Problem within the supported input limits.

The project demonstrates the trade-off between **execution efficiency, memory usage, and solution optimality**.

### Final Takeaway

- **Fractional Greedy:** Best when items can be divided.
- **0/1 Greedy:** Fast approach, but not guaranteed to be optimal.
- **0/1 Dynamic Programming:** Finds the optimal solution when items cannot be divided.

---

## 17. Future Enhancements

- Add a graphical user interface for easier interaction.
- Support larger capacities with memory-efficient DP approaches.
- Add more benchmark configurations.
- Include automated memory measurement.
- Allow users to export detailed results and reports.
- Add visual step-by-step DP table construction.

---

## 18. Author

**Jui Tawde**  

**Project:** Case Study 38 – Performance Comparison of Fractional and 0/1 Knapsack Algorithms

**Subject:** Data Structures and Algorithms

---

*This project was developed for academic learning and demonstrates algorithm design, implementation, testing, benchmarking, and performance analysis.*

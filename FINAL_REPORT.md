# Case Study No. 38: Fractional vs 0/1 Resource Packing
## Final Analytical Report & Individual Viva Guide

**Topic**: Greedy & Dynamic Programming  
**Implementation**: [knapsack.cpp](file:///Users/juitawde/dsa-major/knapsack.cpp) | **Design**: [ALGORITHM_DESIGN.md](file:///Users/juitawde/dsa-major/ALGORITHM_DESIGN.md) | **Benchmarks**: [BENCHMARK_ANALYSIS.md](file:///Users/juitawde/dsa-major/BENCHMARK_ANALYSIS.md) | **Slides**: [PRESENTATION.html](file:///Users/juitawde/dsa-major/PRESENTATION.html)

---

## 1. Executive Summary

In field operations, a team must pack equipment into a backpack of fixed capacity $W$ to maximize total operational value. Whether items can be split (divisible supplies like water or fuel) or must be packed whole (indivisible hardware like radios or generators) fundamentally changes the problem's algorithmic complexity and optimal strategy.

We implemented and evaluated three approaches in C++ (`-O2`):
1. **Fractional Greedy** ($O(n \log n)$ time, $O(n)$ space) — provably optimal for divisible items.
2. **0/1 Greedy Baseline** ($O(n \log n)$ time, $O(n)$ space) — fast heuristic, **not optimal** for indivisible items.
3. **0/1 Dynamic Programming** ($O(nW)$ time, $O(nW)$ space with item reconstruction; $O(W)$ if value-only) — provably optimal for indivisible items.

Across 12 automated test cases (`12/12 PASS`) and controlled scaling benchmarks ($n \in [10, 2000]$, $W \in [100, 25000]$), our experimental evidence confirms that ratio-based greedy can lose up to **89.5%** of optimal value (`TC02`) when applied to indivisible items, while 0/1 DP achieves exact optimality within sub-millisecond to low-millisecond runtimes for realistic field capacities.

---

## 2. Scenario-Specific Analysis

### 2.1 Requirements Driving Algorithm & Data Structure Choice
1. **Divisibility Constraint**: If items are divisible, any remaining capacity can be filled proportionally, giving the problem the **greedy-choice property**. A simple sorted vector of `(name, weight, value)` sorted by $v_i / w_i$ suffices. If items are indivisible, partial selection is forbidden, breaking the greedy-choice property and requiring **stateful subproblem tracking** via a DP table indexed by item $i$ and capacity $w \in [0, W]$.
2. **Capacity Granularity ($W$)**: DP's time and space depend directly on the integer magnitude of $W$. For realistic field packs (e.g., $W = 20\text{ kg}$ to $5000\text{ decagrams}$), $O(nW)$ is fast; if $W$ were measured in milligrams ($W \ge 10^8$), DP would become infeasible in both time and memory.
3. **Need for Item Reconstruction**: Reporting *which* equipment to pack requires backtracking through the $O(nW)$ DP table (whereas value-only queries could use a 1D $O(W)$ array).

### 2.2 Assumptions Made Before Implementation
- **Integer Weights & Capacity**: $W \ge 0$ and $w_i > 0$ are integers so capacity states $0 \dots W$ are discrete array indices.
- **Non-Negative Values**: $v_i \ge 0$ (`long long` to prevent 32-bit overflow).
- **Static Equipment List**: All $n$ items are known upfront (offline packing).
- **Deterministic Tie-Breaking**: Equal $v_i/w_i$ ratios are broken by higher $v_i$, then lexicographically by `name`.

### 2.3 Input Patterns & Edge Cases That Cause Failures or Poor Performance
- **Greedy Traps**: A small high-ratio item blocks a large high-value item that would otherwise fill capacity (`TC01`, `TC02`).
- **Large Capacity $W$ (Pseudo-Polynomial Blowup)**: When $W \gg n$, $O(nW)$ DP degrades linearly in $W$ and 2D DP memory grows to `39.3 MB` at $n=200, W=25000$. Our code guards against $nW > 5 \times 10^7$ cells (~400 MB).
- **Boundary Cases**: $W=0$ (`TC04`), $n=0$ (`TC05`), all items heavier than $W$ (`TC06`, `TC10`), zero-value ballast items (`TC09`), and 64-bit value sums (`TC12`).
- **Invalid Inputs**: Negative capacity, zero/negative weights, or negative values are rejected at input parsing.

---

## 3. Answers to Case Questions & Tasks

### Q1. Greedy Optimal for Fractional vs Fails for 0/1 (Value & Runtime)
In **TC01** ($W=50$, `A_Medkit(10,60)`, `B_Radio(20,100)`, `C_Battery(30,120)`):
- **Fractional Greedy** achieves **240.00** (`A_Medkit` 100%, `B_Radio` 100%, `C_Battery` 66.67%, 100% capacity).
- **0/1 Greedy Baseline** achieves only **160.00** (leaves 20 kg unused, 60% capacity, **27.27% optimality gap**).
- **0/1 DP** achieves **220.00** (`B_Radio` + `C_Battery`, 100% capacity).

In **TC02** ($W=10$, `A_Sensor(1,2)`, `B_Generator(10,19)`):
- **Fractional Greedy**: **19.10** (optimal for fractional).
- **0/1 Greedy Baseline**: **2.00** (catastrophic **89.5%** optimality gap).
- **0/1 DP**: **19.00** (exact optimum).

### Q2. 12-Case Validation Suite
All 12 test cases (`TC01`–`TC12`) in [test_results.txt](file:///Users/juitawde/dsa-major/test_results.txt) passed (`12/12 PASS`), covering counterexamples, field expedition kits, zero/empty boundaries, oversized items, exact fits, ratio ties, zero-value items, and 64-bit overflow safety.

### Q3. Results Table, Analytical Graphs & Observed Trends
See [BENCHMARK_ANALYSIS.md](file:///Users/juitawde/dsa-major/BENCHMARK_ANALYSIS.md) for the complete tables and four PNG charts:
- **Trend 1 (Value Gap)**: `chart_value_comparison.png` shows 0/1 Greedy trailing 0/1 DP whenever indivisible items leave capacity gaps (`TC01`, `TC02`, `TC03`, `TC12`).
- **Trend 2 ($n$ scaling, $W=1000$)**: Fractional Greedy scales as $O(n \log n)$ (`1.49 µs` at $n=10$ to `156.98 µs` at $n=2000$), while 0/1 DP scales linearly (`20.1 µs` to `2345.4 µs`).
- **Trend 3 ($W$ scaling, $n=200$)**: Fractional Greedy remains flat (`8–14.6 µs`), whereas 0/1 DP grows linearly from `38.2 µs` ($W=100$) to `4669.9 µs` ($W=25000$), visually proving DP's pseudo-polynomial $O(nW)$ dependence.

### Q4. Final Recommendation & Trade-Offs
- **Divisible Supplies** $\rightarrow$ **Fractional Greedy** ($O(n \log n)$ time, $O(n)$ space). Optimal, instantaneous, independent of $W$.
- **Indivisible Equipment (Realistic $W$)** $\rightarrow$ **0/1 Dynamic Programming** ($O(nW)$ time, $O(nW)$ space with reconstruction, or $O(W)$ space for value-only).
- **Trade-off**: DP guarantees 0/1 optimality at the cost of pseudo-polynomial dependence on $W$. If $W$ is huge (e.g., $10^9$), weights must be coarsened or solved with Branch-and-Bound.

---

## 4. Individual Viva Preparation (Key Q&A)

1. **Q: Why does Fractional Greedy work with sorting, while 0/1 Greedy fails?**  
   *A:* Fractional packing allows taking partial items, so you can always fill 100% of remaining capacity with the highest value-per-kg material (exchange argument). In 0/1 packing, picking a high-ratio small item can leave a gap that prevents a larger, higher-total-value item from fitting (`TC01`, `TC02`).
2. **Q: Why is 0/1 DP called "pseudo-polynomial" instead of "polynomial"?**  
   *A:* Its runtime $O(nW)$ is polynomial in the *numeric value* of $W$, which is exponential in the *bit-length* $\log_2 W$ of the input. Multiplying $W$ by 10x multiplies runtime by 10x.
3. **Q: How can 0/1 DP space be reduced from $O(nW)$ to $O(W)$?**  
   *A:* By using a 1D array `dp[0..W]` and iterating $w$ **backwards** from $W$ down to $w_i$ so each item is considered at most once. The trade-off is that direct backtracking for item reconstruction is lost.
4. **Q: Why did you use `__int128` in `compareRatio` and `long long` in `dp`?**  
   *A:* Cross-multiplying $v_a \cdot w_b$ avoids floating-point rounding errors on close ratios, and `long long` prevents 32-bit `int` overflow when item values sum past $2^{31}-1$ (`TC12`).
5. **Q: What happens if a user enters $W = -5$ or $w_i = 0$?**  
   *A:* Input validation rejects $W < 0$, $w_i \le 0$ (which would cause division by zero in ratio calculation), and $v_i < 0$ immediately with an error message and exit code `1`.

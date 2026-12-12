# Case Study No. 38: Fractional vs 0/1 Resource Packing
## Algorithm Design Document

---

## 1. Problem Definition

A field team has a backpack with a maximum integer carrying capacity $W \ge 0$ and must select from $n \ge 0$ equipment items. Each item $i \in \{1, \dots, n\}$ has:
- **Name**: identifier string
- **Weight**: positive integer $w_i > 0$
- **Value**: non-negative integer $v_i \ge 0$

We investigate two variants of the resource packing problem using three approaches:

1. **Fractional Resource Packing (Divisible Items)** — *Ratio-Based Greedy*:
   Choose fractions $x_i \in [0, 1]$ to maximize $\sum_{i=1}^{n} v_i x_i$ subject to $\sum_{i=1}^{n} w_i x_i \le W$.
   *(Realistic for bulk supplies such as water, fuel, or rations.)*

2. **0/1 Resource Packing (Indivisible Items)** — *Greedy Baseline vs Dynamic Programming*:
   Choose binary decisions $x_i \in \{0, 1\}$ to maximize $\sum_{i=1}^{n} v_i x_i$ subject to $\sum_{i=1}^{n} w_i x_i \le W$.
   *(Realistic for discrete equipment such as radios, generators, medkits, or tents.)*

---

## 2. Assumptions, Tie-Breaking & Error Handling

- **Input Domain**: $W \in \mathbb{Z}_{\ge 0}$, $n \in [0, 1000]$, $w_i \in \mathbb{Z}_{>0}$, $v_i \in \mathbb{Z}_{\ge 0}$.
- **Invalid Inputs**: Non-numeric inputs, $W < 0$, $n < 0$, $n > 1000$, $w_i \le 0$, or $v_i < 0$ are rejected immediately with a clear error message and exit code `1`.
- **Arithmetic Safety**: Ratio comparisons use exact 128-bit cross-multiplication (`v_a * w_b > v_b * w_a`) to avoid floating-point precision loss. DP totals use `long long` (64-bit signed integers) to prevent overflow on large values (verified in `TC12`).
- **Tie-Breaking**: Items with equal $v_i / w_i$ ratio are ordered by higher $v_i$, then lexicographically by `name`. For Fractional Packing, any tie order yields the same optimal value; for 0/1 Greedy Baseline, tie order can affect which whole item fits.
- **DP Capacity Guard**: The 2D DP table is guarded at $5 \times 10^7$ cells (~400 MB) to prevent out-of-memory failures on huge $W$. *(Note: if only the maximum value is needed without item reconstruction, 0/1 DP can be space-optimized to $O(W)$.)*

---

## 3. Pseudocode

### 3.1 Fractional Resource Packing — Ratio-Based Greedy
```text
ALGORITHM FractionalGreedy(items, W):
    if W <= 0 or items is empty: return 0
    Sort items in descending order of (item.value / item.weight)
    remaining <- W
    totalValue <- 0
    for each item in items:
        if remaining == 0: break
        if item.weight <= remaining:
            totalValue <- totalValue + item.value
            remaining <- remaining - item.weight
            record item (100%)
        else:
            fraction <- remaining / item.weight
            totalValue <- totalValue + item.value * fraction
            remaining <- 0
            record item (fraction * 100%)
    return totalValue
```

### 3.2 0/1 Resource Packing — Greedy Baseline (Comparison Only)
```text
ALGORITHM GreedyZeroOne(items, W):
    if W <= 0 or items is empty: return 0
    Sort items in descending order of (item.value / item.weight)
    remaining <- W
    totalValue <- 0
    for each item in items:
        if item.weight <= remaining:
            totalValue <- totalValue + item.value
            remaining <- remaining - item.weight
            record item (100%)
    return totalValue
```

### 3.3 0/1 Resource Packing — Dynamic Programming
```text
ALGORITHM ZeroOneDP(items, W):
    n <- length(items)
    if W <= 0 or n == 0: return 0
    Allocate dp[0..n][0..W] initialized to 0
    for i <- 1 to n:
        wt <- items[i-1].weight
        val <- items[i-1].value
        for w <- 0 to W:
            dp[i][w] <- dp[i-1][w]
            if wt <= w:
                dp[i][w] <- max(dp[i][w], val + dp[i-1][w - wt])
    // Backtrack from dp[n][W] to reconstruct chosen items
    w <- W
    for i <- n downto 1:
        if dp[i][w] != dp[i-1][w]:
            record items[i-1] (100%)
            w <- w - items[i-1].weight
    return dp[n][W]
```

---

## 4. Correctness Reasoning

### 4.1 Why Fractional Greedy is Optimal (Exchange Argument)
Suppose an optimal fractional solution $S^*$ differs from the greedy solution $S^G$ at the first item $k$ (sorted by descending $v_i / w_i$). Since $S^G$ takes as much of item $k$ as fits, $S^*$ must contain less of item $k$ and instead use weight $\Delta > 0$ from lower-ratio items ($v_j / w_j \le v_k / w_k$). Replacing $\Delta$ weight of those lower-ratio items with $\Delta$ weight of item $k$ cannot decrease total value. Repeating this exchange transforms $S^*$ into $S^G$ without losing value, proving $S^G$ is optimal.

### 4.2 Why Ratio-Based Greedy Fails for 0/1 Packing (Counterexample)
Consider $W = 50$ with 3 indivisible items (`TC01`):
- `A_Medkit`: $w = 10, v = 60$ (ratio $6.0$)
- `B_Radio`: $w = 20, v = 100$ (ratio $5.0$)
- `C_Battery`: $w = 30, v = 120$ (ratio $4.0$)

- **0/1 Greedy** picks `A_Medkit` ($w=10, v=60$) and `B_Radio` ($w=20, v=100$), leaving $20$ unused capacity (60% utilization). Total value = **160**.
- **0/1 Optimal DP** skips `A_Medkit` and picks `B_Radio` + `C_Battery` ($w=20+30=50$), utilizing 100% capacity. Total value = **220** (Greedy has a **27.27% optimality gap**).
- **Fractional Greedy** takes `A_Medkit` (100%), `B_Radio` (100%), and `C_Battery` (66.67%), achieving **240**.

Even more starkly (`TC02`, $W = 10$): `A_Sensor` ($w=1, v=2$, ratio $2.0$) vs `B_Generator` ($w=10, v=19$, ratio $1.9$). Greedy picks `A_Sensor` for value **2**, whereas DP picks `B_Generator` for value **19** — Greedy loses **89.5%** of optimal value!

### 4.3 Why 0/1 DP is Optimal
Let $OPT(i, w)$ be the maximum value using a subset of the first $i$ items with capacity $w$. Item $i$ is either excluded ($OPT(i-1, w)$) or included if $w_i \le w$ ($v_i + OPT(i-1, w - w_i)$). Thus:
$$OPT(i, w) = \max\big(OPT(i-1, w),\; v_i + OPT(i-1, w - w_i)\big)$$
This recurrence satisfies **optimal substructure** and **overlapping subproblems**, guaranteeing the exact global optimum for 0/1 packing.

---

## 5. Complexity Summary

| Algorithm | Time Complexity | Auxiliary Space | Optimality |
| :--- | :--- | :--- | :--- |
| Fractional Greedy | $O(n \log n)$ | $O(n)$ | **Optimal** for divisible items |
| 0/1 Greedy Baseline | $O(n \log n)$ | $O(n)$ | **Suboptimal** for 0/1 items |
| 0/1 Dynamic Programming | $O(nW)$ | $O(nW)$ *(or $O(W)$ value-only)* | **Optimal** for 0/1 items |

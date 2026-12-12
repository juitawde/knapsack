#!/usr/bin/env python3
import csv
from pathlib import Path
import matplotlib.pyplot as plt
import numpy as np


def load_functional_results(csv_path: Path):
    rows = []
    with csv_path.open("r", newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for row in reader:
            rows.append({
                "id": row["test_id"],
                "name": row["test_name"],
                "capacity": int(row["capacity"]),
                "n": int(row["resource_count"]),
                "frac": float(row["fractional_greedy_actual"]),
                "greedy01": float(row["greedy_01_actual"]),
                "dp": float(row["dp_01_actual"]),
                "status": row["status"],
            })
    return rows


def load_benchmark_results(csv_path: Path):
    rows = []
    with csv_path.open("r", newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for row in reader:
            rows.append({
                "id": row["benchmark_id"],
                "n": int(row["n"]),
                "W": int(row["W"]),
                "frac_us": float(row["fractional_greedy_us"]),
                "greedy01_us": float(row["greedy_01_us"]),
                "dp_us": float(row["dp_01_us"]),
                "unit": row["time_unit"],
            })
    return rows


def plot_graph1_three_algorithms(func_rows, out_path: Path):
    ids = [r["id"] for r in func_rows]
    frac = [r["frac"] for r in func_rows]
    g01 = [r["greedy01"] for r in func_rows]
    dp = [r["dp"] for r in func_rows]

    x = np.arange(len(ids))
    width = 0.26

    fig, ax = plt.subplots(figsize=(13, 6))
    b1 = ax.bar(x - width, frac, width, label="Fractional Greedy", color="#16a34a")
    b2 = ax.bar(x, g01, width, label="0/1 Greedy", color="#d97706")
    b3 = ax.bar(x + width, dp, width, label="0/1 Dynamic Programming", color="#2563eb")

    ax.set_title("Graph 1: Three-Algorithm Result Comparison (All 12 Functional Test Cases)", fontsize=14, fontweight="bold", pad=14)
    ax.set_xlabel("Functional Test Case ID", fontsize=11, fontweight="bold")
    ax.set_ylabel("Total Value Obtained", fontsize=11, fontweight="bold")
    ax.set_xticks(x)
    ax.set_xticklabels(ids, fontsize=10)
    ax.set_ylim(0, max(frac) * 1.15)
    ax.grid(axis="y", linestyle="--", alpha=0.4)
    ax.legend(frameon=True, fontsize=10)

    for bars in (b1, b2, b3):
        for bar in bars:
            h = bar.get_height()
            if h > 0:
                ax.annotate(f"{h:.1f}" if h % 1 != 0 else f"{int(h)}",
                            xy=(bar.get_x() + bar.get_width() / 2, h),
                            xytext=(0, 3), textcoords="offset points",
                            ha="center", va="bottom", fontsize=7.5, rotation=90)

    fig.tight_layout()
    fig.savefig(out_path, dpi=300)
    plt.close(fig)


def plot_graph2_greedy_vs_dp(func_rows, out_path: Path):
    ids = [r["id"] for r in func_rows]
    g01 = [r["greedy01"] for r in func_rows]
    dp = [r["dp"] for r in func_rows]

    x = np.arange(len(ids))
    width = 0.35

    fig, ax = plt.subplots(figsize=(13, 6))
    b1 = ax.bar(x - width / 2, g01, width, label="0/1 Greedy (Baseline)", color="#d97706")
    b2 = ax.bar(x + width / 2, dp, width, label="0/1 Dynamic Programming (Optimal)", color="#2563eb")

    for i, r in enumerate(func_rows):
        if r["dp"] > r["greedy01"] + 1e-6:
            ax.axvspan(i - 0.45, i + 0.45, color="#fef08a", alpha=0.45, zorder=0)
            diff = r["dp"] - r["greedy01"]
            ax.annotate(f"DP +{diff:.0f}",
                        xy=(i + width / 2, r["dp"]),
                        xytext=(0, 18), textcoords="offset points",
                        ha="center", va="bottom", fontsize=8.5, fontweight="bold", color="#b91c1c",
                        bbox=dict(boxstyle="round,pad=0.2", fc="#fee2e2", ec="#ef4444", lw=0.8))

    for bars in (b1, b2):
        for bar in bars:
            h = bar.get_height()
            if h > 0:
                ax.annotate(f"{int(h)}",
                            xy=(bar.get_x() + bar.get_width() / 2, h),
                            xytext=(0, 3), textcoords="offset points",
                            ha="center", va="bottom", fontsize=8)

    ax.set_title("Graph 2: 0/1 Greedy vs 0/1 Dynamic Programming (Highlighted = DP Outperforms Greedy)", fontsize=13.5, fontweight="bold", pad=14)
    ax.set_xlabel("Functional Test Case ID", fontsize=11, fontweight="bold")
    ax.set_ylabel("Total Value Obtained", fontsize=11, fontweight="bold")
    ax.set_xticks(x)
    ax.set_xticklabels(ids, fontsize=10)
    ax.set_ylim(0, max(dp) * 1.22)
    ax.grid(axis="y", linestyle="--", alpha=0.4)
    ax.legend(frameon=True, fontsize=10)

    fig.tight_layout()
    fig.savefig(out_path, dpi=300)
    plt.close(fig)


def plot_graph3_execution_time(bench_rows, out_path: Path):
    ns = [r["n"] for r in bench_rows]
    frac_us = [r["frac_us"] for r in bench_rows]
    g01_us = [r["greedy01_us"] for r in bench_rows]
    dp_us = [r["dp_us"] for r in bench_rows]

    fig, ax = plt.subplots(figsize=(10, 6))
    ax.plot(ns, dp_us, marker="o", linewidth=2.4, color="#2563eb", label="0/1 Dynamic Programming — O(nW)")
    ax.plot(ns, frac_us, marker="s", linewidth=2.2, color="#16a34a", label="Fractional Greedy — O(n log n)")
    ax.plot(ns, g01_us, marker="^", linewidth=2.2, linestyle="--", color="#d97706", label="0/1 Greedy Baseline — O(n log n)")

    for n, y in zip(ns, dp_us):
        ax.annotate(f"{y:.1f}", xy=(n, y), xytext=(0, 7), textcoords="offset points", ha="center", fontsize=8.5, color="#1e3a8a")

    ax.set_title("Graph 3: Average Execution Time Comparison (30 Trials per Configuration)", fontsize=13.5, fontweight="bold", pad=14)
    ax.set_xlabel("Number of Resources (n)  [with W = 10 * n]", fontsize=11, fontweight="bold")
    ax.set_ylabel("Average Execution Time (microseconds)", fontsize=11, fontweight="bold")
    ax.set_xticks(ns)
    ax.grid(True, linestyle="--", alpha=0.4)
    ax.legend(frameon=True, fontsize=10)

    fig.tight_layout()
    fig.savefig(out_path, dpi=300)
    plt.close(fig)


def plot_graph4_theoretical_space(bench_rows, out_path: Path):
    ns = [r["n"] for r in bench_rows]
    ws = [r["W"] for r in bench_rows]

    greedy_kb = [(n * 40.0) / 1024.0 for n in ns]
    dp_kb = [((n + 1) * (w + 1) * 8.0) / 1024.0 for n, w in zip(ns, ws)]

    x = np.arange(len(ns))
    width = 0.26

    fig, ax = plt.subplots(figsize=(10.5, 6))
    ax.bar(x - width, greedy_kb, width, label="Fractional Greedy — O(n) [40n bytes]", color="#16a34a")
    ax.bar(x, greedy_kb, width, label="0/1 Greedy — O(n) [40n bytes]", color="#d97706")
    b3 = ax.bar(x + width, dp_kb, width, label="0/1 DP 2D Table — O(nW) [8(n+1)(W+1) bytes]", color="#2563eb")

    ax.set_yscale("log")
    ax.set_title("Graph 4: Theoretical Auxiliary Space-Complexity Comparison (Log Scale)", fontsize=13.5, fontweight="bold", pad=14)
    ax.set_xlabel("Benchmark Configuration (n resources, Capacity W = 10 * n)", fontsize=11, fontweight="bold")
    ax.set_ylabel("Theoretical Auxiliary Memory (KB, log10 scale)", fontsize=11, fontweight="bold")
    ax.set_xticks(x)
    ax.set_xticklabels([f"{r['id']}\n(n={r['n']}, W={r['W']})" for r in bench_rows], fontsize=9.5)
    ax.grid(axis="y", which="both", linestyle="--", alpha=0.4)
    ax.legend(frameon=True, fontsize=9.5)

    for bar in b3:
        h = bar.get_height()
        label = f"{h / 1024:.2f} MB" if h >= 1024 else f"{h:.1f} KB"
        ax.annotate(label, xy=(bar.get_x() + bar.get_width() / 2, h),
                    xytext=(0, 4), textcoords="offset points", ha="center", fontsize=8, color="#1e3a8a")

    fig.tight_layout()
    fig.savefig(out_path, dpi=300)
    plt.close(fig)


def main():
    base = Path("/Users/juitawde/dsa-major")
    graphs_dir = base / "graphs"
    graphs_dir.mkdir(exist_ok=True)

    func_rows = load_functional_results(base / "functional_test_results.csv")
    bench_rows = load_benchmark_results(base / "benchmark_results.csv")

    plot_graph1_three_algorithms(func_rows, graphs_dir / "algorithm_result_comparison.png")
    plot_graph2_greedy_vs_dp(func_rows, graphs_dir / "greedy_vs_dp_comparison.png")
    plot_graph3_execution_time(bench_rows, graphs_dir / "execution_time_comparison.png")
    plot_graph4_theoretical_space(bench_rows, graphs_dir / "memory_usage_comparison.png")

    print("Generated 4 Matplotlib PNG graphs in", graphs_dir)


if __name__ == "__main__":
    main()

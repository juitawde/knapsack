#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip> 
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Item {
    string name;
    int weight;
    long long value;
};

struct Result {
    double totalWeight = 0.0;
    double totalValue = 0.0;
    bool feasible = true;
    string note;
    vector<string> selectedItems;
};

// Sort items by value/weight ratio in descending order using exact integer cross-multiplication.
// Deterministic tie-breaking: lexicographically by item name (a.name < b.name).
bool compareRatio(const Item& a, const Item& b) {
    __int128 left = static_cast<__int128>(a.value) * b.weight;
    __int128 right = static_cast<__int128>(b.value) * a.weight;

    if (left != right)
        return left > right;

    return a.name < b.name;
}

string formatPercent(double pct) {
    ostringstream oss;
    oss << fixed << setprecision(2) << pct;
    return oss.str();
}

// Display the result for one algorithm
void displayResult(const string& title, const Result& result) {
    cout << "\n" << title << "\n";
    cout << "------------------------------------\n";

    if (!result.feasible) {
        cout << "Skipped: " << result.note << "\n";
        return;
    }

    if (result.selectedItems.empty()) {
        cout << "No items selected.\n";
    } else {
        for (const string& item : result.selectedItems) {
            cout << "- " << item << "\n";
        }
    }

    cout << "Total weight : " << fixed << setprecision(2) << result.totalWeight << "\n";
    cout << "Total value  : " << fixed << setprecision(2) << result.totalValue << "\n";
}

// 1. Fractional Knapsack using Greedy: O(n log n) time, O(n) auxiliary space
Result fractionalKnapsack(vector<Item> items, int capacity) {
    Result result;
    if (capacity <= 0 || items.empty())
        return result;

    sort(items.begin(), items.end(), compareRatio);

    int remainingCapacity = capacity;

    for (const Item& item : items) {
        if (remainingCapacity == 0)
            break;

        if (item.weight <= remainingCapacity) {
            result.totalWeight += item.weight;
            result.totalValue += static_cast<double>(item.value);
            remainingCapacity -= item.weight;
            result.selectedItems.push_back(item.name + " (100%)");
        } else {
            double fraction = static_cast<double>(remainingCapacity) / item.weight;
            result.totalWeight += remainingCapacity;
            result.totalValue += static_cast<double>(item.value) * fraction;
            result.selectedItems.push_back(
                item.name + " (" + formatPercent(fraction * 100.0) + "%)"
            );
            remainingCapacity = 0;
        }
    }

    return result;
}

// 2. 0/1 Knapsack using Greedy (comparison baseline): O(n log n) time, O(n) auxiliary space
Result greedyZeroOne(vector<Item> items, int capacity) {
    Result result;
    if (capacity <= 0 || items.empty())
        return result;

    sort(items.begin(), items.end(), compareRatio);

    int remainingCapacity = capacity;

    for (const Item& item : items) {
        if (item.weight <= remainingCapacity) {
            remainingCapacity -= item.weight;
            result.totalWeight += item.weight;
            result.totalValue += static_cast<double>(item.value);
            result.selectedItems.push_back(item.name + " (100%)");
        }
    }

    return result;
}

// 3. 0/1 Knapsack using 2D Dynamic Programming: O(nW) time, O(nW) auxiliary space
Result zeroOneKnapsack(const vector<Item>& items, int capacity) {
    Result result;
    int n = static_cast<int>(items.size());
    if (capacity <= 0 || n == 0)
        return result;

    // Guard against excessive DP table memory (> 50M cells)
    long long cells = 1LL * (n + 1) * (capacity + 1);
    if (cells > 50000000LL) {
        result.feasible = false;
        result.note = "DP table size exceeds 50M cells; reduce capacity W.";
        return result;
    }

    vector<vector<long long>> dp(n + 1, vector<long long>(capacity + 1, 0));

    for (int i = 1; i <= n; i++) {
        int wt = items[i - 1].weight;
        long long val = items[i - 1].value;
        for (int w = 0; w <= capacity; w++) {
            // If we don't take the current item, the value is the same as without it
            dp[i][w] = dp[i - 1][w];
            // If the current item's weight is less than or equal to the current capacity, consider including it
            if (wt <= w) {
                // Take the maximum of including or excluding the current item
                dp[i][w] = max(dp[i][w], val + dp[i - 1][w - wt]);
            }
        }
    }

    // Reconstruct selected items
    int w = capacity;
    // Backtrack to find which items were included in the optimal solution
    for (int i = n; i >= 1; i--) {
        // If the value at dp[i][w] is different from dp[i-1][w], it means item i-1 was included because including it increased the total value
        if (dp[i][w] != dp[i - 1][w]) {
            // Item i-1 was included in the optimal solution
            const Item& item = items[i - 1];
            // Add the item to the selected items list with 100% inclusion
            result.selectedItems.push_back(item.name + " (100%)");
            // Update the total weight and reduce the remaining capacity accordingly
            result.totalWeight += item.weight;
            // Reduce the remaining capacity by the weight of the included item
            w -= item.weight;
        }
    }

    // The selected items were added in reverse order during backtracking, so we reverse the list to maintain the original order
    reverse(result.selectedItems.begin(), result.selectedItems.end());
    // Set the total value of the optimal solution found by the DP algorithm
    result.totalValue = static_cast<double>(dp[n][capacity]);

    return result;
}

bool approxEqual(double a, double b, double eps = 0.01) {
    return fabs(a - b) <= eps;
}

// ---------------- PART A: FUNCTIONAL TESTING ----------------

struct TestCase {
    string id;
    string name;
    int capacity;
    vector<Item> items;
    double expectedFractional;
    double expectedGreedy01;
    double expectedZeroOneDP;
};

vector<TestCase> buildTestCases() {
    return {
        {"TC01", "Greedy Counterexample", 50,
         {{"A", 10, 60}, {"B", 20, 100}, {"C", 30, 120}},
         240.0, 160.0, 220.0},
        {"TC02", "Small Capacity", 10,
         {{"A", 6, 30}, {"B", 5, 24}, {"C", 5, 20}},
         49.20, 30.0, 44.0},
        {"TC03", "Equal Ratios", 8,
         {{"A", 4, 40}, {"B", 5, 50}, {"C", 3, 30}},
         80.0, 70.0, 80.0},
        {"TC04", "Zero Capacity", 0,
         {{"A", 2, 20}, {"B", 3, 30}},
         0.0, 0.0, 0.0},
        {"TC05", "No Resources", 10,
         {},
         0.0, 0.0, 0.0},
        {"TC06", "All Resources Too Heavy", 10,
         {{"A", 12, 100}, {"B", 15, 120}},
         83.33, 0.0, 0.0},
        {"TC07", "Zero-Value Resources", 10,
         {{"A", 5, 0}, {"B", 4, 0}},
         0.0, 0.0, 0.0},
        {"TC08", "Equal Weights", 10,
         {{"A", 5, 10}, {"B", 5, 10}},
         20.0, 20.0, 20.0},
        {"TC09", "Different Ratios", 7,
         {{"A", 3, 5}, {"B", 4, 6}, {"C", 5, 10}},
         13.33, 10.0, 11.0},
        {"TC10", "Multiple Combinations", 10,
         {{"A", 2, 12}, {"B", 3, 14}, {"C", 5, 25}, {"D", 6, 30}},
         52.0, 51.0, 51.0},
        {"TC11", "Larger Resource Weights", 12,
         {{"A", 7, 42}, {"B", 6, 40}, {"C", 5, 30}},
         76.0, 70.0, 72.0},
        {"TC12", "Exact Capacity Fit", 15,
         {{"A", 5, 30}, {"B", 10, 70}, {"C", 8, 50}},
         101.25, 100.0, 100.0}
    };
}

string joinItems(const vector<string>& items) {
    if (items.empty()) return "None";
    ostringstream oss;
    for (size_t i = 0; i < items.size(); i++) {
        if (i > 0) oss << ", ";
        oss << items[i];
    }
    return oss.str();
}

int runFunctionalTests() {
    vector<TestCase> tests = buildTestCases();
    int passed = 0;
    int failed = 0;

    ofstream csv("functional_test_results.csv");
    csv << "test_id,test_name,capacity,resource_count,fractional_greedy_actual,greedy_01_actual,dp_01_actual,"
        << "fractional_greedy_expected,greedy_01_expected,dp_01_expected,status\n";

    cout << "====================================================================\n";
    cout << "        CASE STUDY 38: FUNCTIONAL TESTING (12 TEST CASES)\n";
    cout << "====================================================================\n";

    for (const auto& tc : tests) {
        // Fresh copies ensure original input data is preserved for all three algorithms
        vector<Item> itemsFrac = tc.items;
        vector<Item> itemsG01 = tc.items;
        vector<Item> itemsDP = tc.items;

        Result frac = fractionalKnapsack(itemsFrac, tc.capacity);
        Result g01 = greedyZeroOne(itemsG01, tc.capacity);
        Result dp = zeroOneKnapsack(itemsDP, tc.capacity);

        bool ok = approxEqual(frac.totalValue, tc.expectedFractional)
               && approxEqual(g01.totalValue, tc.expectedGreedy01)
               && approxEqual(dp.totalValue, tc.expectedZeroOneDP);

        if (ok) passed++;
        else failed++;

        cout << "\n[" << tc.id << "] " << tc.name << "\n";
        cout << "Capacity: " << tc.capacity << " | Resources (" << tc.items.size() << "): ";
        if (tc.items.empty()) {
            cout << "No resources\n";
        } else {
            for (size_t i = 0; i < tc.items.size(); i++) {
                if (i > 0) cout << ", ";
                cout << tc.items[i].name << "(w=" << tc.items[i].weight << ", v=" << tc.items[i].value << ")";
            }
            cout << "\n";
        }

        cout << fixed << setprecision(2);
        cout << "  Fractional Greedy : Value = " << setw(6) << frac.totalValue
             << " (Expected: " << tc.expectedFractional << "), Weight = " << frac.totalWeight
             << ", Selected: " << joinItems(frac.selectedItems) << "\n";
        cout << "  0/1 Greedy        : Value = " << setw(6) << g01.totalValue
             << " (Expected: " << tc.expectedGreedy01 << "), Weight = " << g01.totalWeight
             << ", Selected: " << joinItems(g01.selectedItems) << "\n";
        cout << "  0/1 DP            : Value = " << setw(6) << dp.totalValue
             << " (Expected: " << tc.expectedZeroOneDP << "), Weight = " << dp.totalWeight
             << ", Selected: " << joinItems(dp.selectedItems) << "\n";
        cout << "  Result: " << (ok ? "PASS" : "FAIL") << "\n";

        csv << tc.id << ",\"" << tc.name << "\"," << tc.capacity << "," << tc.items.size() << ","
            << fixed << setprecision(2)
            << frac.totalValue << "," << g01.totalValue << "," << dp.totalValue << ","
            << tc.expectedFractional << "," << tc.expectedGreedy01 << "," << tc.expectedZeroOneDP << ","
            << (ok ? "PASS" : "FAIL") << "\n";
    }

    csv.close();

    cout << "\n====================================================================\n";
    cout << "FUNCTIONAL TESTING SUMMARY: " << passed << " PASSED, " << failed << " FAILED (Total: " << tests.size() << ")\n";
    cout << "Saved CSV: functional_test_results.csv\n";
    cout << "====================================================================\n";

    return (failed == 0) ? 0 : 1;
}

// ---------------- PART B: PERFORMANCE BENCHMARKING ----------------

struct BenchConfig {
    string id;
    int n;
    int W;
};

vector<Item> generateDeterministicDataset(int n, unsigned int seed) {
    mt19937 rng(seed);
    uniform_int_distribution<int> weightDist(1, 50);
    uniform_int_distribution<long long> valueDist(10, 500);

    vector<Item> items;
    items.reserve(n);
    for (int i = 0; i < n; i++) {
        items.push_back({
            "Item_" + to_string(i + 1),
            weightDist(rng),
            valueDist(rng)
        });
    }
    return items;
}

int runBenchmarks() {
    vector<BenchConfig> configs = {
        {"B01", 10, 100},
        {"B02", 50, 500},
        {"B03", 100, 1000},
        {"B04", 200, 2000},
        {"B05", 500, 5000}
    };

    const int trials = 30;
    const unsigned int baseSeed = 20260438u;

    ofstream csv("benchmark_results.csv");
    csv << "benchmark_id,n,W,fractional_greedy_us,greedy_01_us,dp_01_us,time_unit\n";

    cout << "====================================================================\n";
    cout << "     CASE STUDY 38: PERFORMANCE BENCHMARKING (" << trials << " TRIALS EACH)\n";
    cout << "====================================================================\n";
    cout << left << setw(8) << "ID"
         << setw(8) << "n"
         << setw(10) << "W"
         << setw(18) << "FracGreedy (us)"
         << setw(18) << "Greedy01 (us)"
         << "0/1 DP (us)\n";
    cout << "--------------------------------------------------------------------\n";

    volatile double sink = 0.0; // Prevent dead-code elimination by optimizer

    for (size_t idx = 0; idx < configs.size(); idx++) {
        const auto& cfg = configs[idx];
        // Data generation excluded from timing
        vector<Item> dataset = generateDeterministicDataset(cfg.n, baseSeed + static_cast<unsigned int>(idx));

        double totalFracUs = 0.0;
        double totalG01Us = 0.0;
        double totalDpUs = 0.0;

        for (int t = 0; t < trials; t++) {
            // 1. Fractional Greedy
            auto t1 = chrono::high_resolution_clock::now();
            Result rFrac = fractionalKnapsack(dataset, cfg.W);
            auto t2 = chrono::high_resolution_clock::now();
            totalFracUs += chrono::duration<double, micro>(t2 - t1).count();
            sink += rFrac.totalValue;

            // 2. 0/1 Greedy
            auto t3 = chrono::high_resolution_clock::now();
            Result rG01 = greedyZeroOne(dataset, cfg.W);
            auto t4 = chrono::high_resolution_clock::now();
            totalG01Us += chrono::duration<double, micro>(t4 - t3).count();
            sink += rG01.totalValue;

            // 3. 0/1 DP
            auto t5 = chrono::high_resolution_clock::now();
            Result rDP = zeroOneKnapsack(dataset, cfg.W);
            auto t6 = chrono::high_resolution_clock::now();
            totalDpUs += chrono::duration<double, micro>(t6 - t5).count();
            sink += rDP.totalValue;
        }

        double avgFracUs = totalFracUs / trials;
        double avgG01Us = totalG01Us / trials;
        double avgDpUs = totalDpUs / trials;

        cout << left << setw(8) << cfg.id
             << setw(8) << cfg.n
             << setw(10) << cfg.W
             << fixed << setprecision(3)
             << setw(18) << avgFracUs
             << setw(18) << avgG01Us
             << avgDpUs << "\n";

        csv << cfg.id << "," << cfg.n << "," << cfg.W << ","
            << fixed << setprecision(3)
            << avgFracUs << "," << avgG01Us << "," << avgDpUs << ",microseconds\n";
    }

    (void)sink;
    csv.close();

    cout << "--------------------------------------------------------------------\n";
    cout << "Saved CSV: benchmark_results.csv\n";
    return 0;
}

// ---------------- INTERACTIVE MODE ----------------

int main(int argc, char* argv[]) {
    if (argc > 1) {
        string arg = argv[1];
        if (arg == "--run-tests") {
            return runFunctionalTests();
        }
        if (arg == "--bench") {
            return runBenchmarks();
        }
        cerr << "Unknown option: " << arg << "\nUsage: " << argv[0] << " [--run-tests | --bench]\n";
        return 1;
    }

    int n, capacity;

    cout << "========================================\n";
    cout << " FRACTIONAL VS 0/1 RESOURCE PACKING\n";
    cout << "========================================\n";

    // Input capacity
    cout << "\nEnter maximum carrying capacity: ";
    if (!(cin >> capacity) || capacity < 0) {
        cout << "Error: Capacity must be a non-negative integer.\n";
        return 1;
    }

    // Input number of items
    cout << "Enter number of items: ";
    if (!(cin >> n) || n < 0 || n > 1000) {
        cout << "Error: Enter a number of items between 0 and 1000.\n";
        return 1;
    }

    vector<Item> items(n);

    // Input item details
    for (int i = 0; i < n; i++) {
        cout << "\nEnter details for Item " << i + 1 << ":\n";

        cout << "Name: ";
        if (!(cin >> items[i].name)) {
            cout << "Error: Invalid item name.\n";
            return 1;
        }

        cout << "Weight: ";
        if (!(cin >> items[i].weight) || items[i].weight <= 0) {
            cout << "Error: Weight must be a positive integer.\n";
            return 1;
        }

        cout << "Value: ";
        if (!(cin >> items[i].value) || items[i].value < 0) {
            cout << "Error: Value cannot be negative.\n";
            return 1;
        }
    }

    // Display entered items
    cout << "\n========================================\n";
    cout << "             INPUT SUMMARY\n";
    cout << "========================================\n";

    cout << left << setw(18) << "Item"
         << setw(12) << "Weight"
         << setw(12) << "Value"
         << "Ratio\n";

    for (const Item& item : items) {
        cout << left << setw(18) << item.name
             << setw(12) << item.weight
             << setw(12) << item.value
             << fixed << setprecision(2)
             << static_cast<double>(item.value) / item.weight
             << "\n";
    }

    cout << "\nCarrying capacity: " << capacity << "\n";

    // Run all 3 algorithms
    Result fractional = fractionalKnapsack(items, capacity);
    Result greedy = greedyZeroOne(items, capacity);
    Result dp = zeroOneKnapsack(items, capacity);

    // Display results
    cout << fixed << setprecision(2);

    cout << "\n====================================================================\n";
    cout << "                         ALGORITHM RESULTS\n";
    cout << "====================================================================\n";

    displayResult("1. Fractional Knapsack - Greedy", fractional);
    displayResult("2. 0/1 Knapsack - Greedy Baseline", greedy);
    displayResult("3. 0/1 Knapsack - Dynamic Programming", dp);

    // Comparison summary
    auto capPct = [capacity](double used) -> double {
        return (capacity > 0) ? (used * 100.0 / capacity) : 0.0;
    };

    cout << "\n====================================================================\n";
    cout << "                         FINAL COMPARISON\n";
    cout << "====================================================================\n";
    cout << left << setw(28) << "Algorithm"
         << setw(12) << "Weight"
         << setw(12) << "Cap Used"
         << setw(14) << "Max Value"
         << "Status\n";
    cout << "--------------------------------------------------------------------\n";

    cout << left << setw(28) << "Fractional Greedy"
         << setw(12) << fractional.totalWeight
         << setw(12) << (formatPercent(capPct(fractional.totalWeight)) + "%")
         << setw(14) << fractional.totalValue
         << "Optimal (Divisible)\n";

    string greedyStatus = (!dp.feasible) ? "Baseline (0/1)"
                        : (approxEqual(greedy.totalValue, dp.totalValue) ? "Matches 0/1 Opt" : "Suboptimal (0/1)");
    cout << left << setw(28) << "0/1 Greedy Baseline"
         << setw(12) << greedy.totalWeight
         << setw(12) << (formatPercent(capPct(greedy.totalWeight)) + "%")
         << setw(14) << greedy.totalValue
         << greedyStatus << "\n";

    cout << left << setw(28) << "0/1 Dynamic Programming"
         << setw(12) << (dp.feasible ? dp.totalWeight : 0.0)
         << setw(12) << (dp.feasible ? (formatPercent(capPct(dp.totalWeight)) + "%") : "N/A")
         << setw(14) << (dp.feasible ? dp.totalValue : 0.0)
         << (dp.feasible ? "Optimal (0/1)" : "Skipped") << "\n";

    if (dp.feasible && dp.totalValue > greedy.totalValue + 1e-6) {
        double gap = dp.totalValue - greedy.totalValue;
        double gapPct = (dp.totalValue > 0) ? (gap * 100.0 / dp.totalValue) : 0.0;
        cout << "\n0/1 Greedy Optimality Gap: -" << gap << " (" << formatPercent(gapPct)
             << "% below optimal 0/1 DP)\n";
    }

    cout << "\n====================================================================\n";
    cout << "                        COMPLEXITY SUMMARY\n";
    cout << "====================================================================\n";
    cout << "Fractional Greedy       : Time O(n log n), Space O(n)\n";
    cout << "0/1 Greedy Baseline     : Time O(n log n), Space O(n)\n";
    cout << "0/1 Dynamic Programming : Time O(nW),      Space O(nW)\n";

    return 0;
}

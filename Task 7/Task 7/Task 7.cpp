#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

// Dynamic Programming solution for the knapsack problem
// Finds the maximum number of items that fit in the budget
void dpknapsack(const vector<int>& prices, int n, int budget) {

    // dp[i][j] = max items using first i items with budget j
    vector<vector<int>> dp(n + 1, vector<int>(budget + 1, 0));

    // Fill the dp table
    for (int i = 1; i <= n; i++) {
        int price = prices[i - 1];

        for (int j = 0; j <= budget; j++) {
            if (price <= j)
                dp[i][j] = max(1 + dp[i - 1][j - price], dp[i - 1][j]);
            else
                dp[i][j] = dp[i - 1][j];
        }
    }

    // Print chosen items
    cout << "Items chosen (DP): ";
    int j = budget;
    for (int i = n; i > 0; i--) {
        if (dp[i][j] != dp[i - 1][j]) {
            cout << prices[i - 1] << " ";
            j -= prices[i - 1];
        }
    }

    cout << "\nNumber of items: " << dp[n][budget] << endl;
}

// Bubble sort to sort prices from smallest to largest
void bubblesort(vector<int>& arr) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }
    }
}

// Greedy solution: always pick the cheapest item first
void greedyknapsack(vector<int> prices, int budget) {

    // Sort prices
    bubblesort(prices);

    int total = 0;
    cout << "Items chosen (Greedy): ";

    // Add items while budget allows
    for (int price : prices) {
        if (total + price <= budget) {
            cout << price << " ";
            total += price;
        }
    }

    cout << "\nTotal spent: " << total << endl;
}

int main() {

    int budget, n;

    cout << "Enter your budget: ";
    cin >> budget;

    cout << "Number of items: ";
    cin >> n;

    // Store item prices
    vector<int> prices(n);

    for (int i = 0; i < n; i++) {
        cout << "Enter price of item " << i + 1 << ": ";
        cin >> prices[i];
    }

    cout << "\nGreedy Knapsack\n";
    greedyknapsack(prices, budget);

    cout << "\nDynamic Programming Knapsack\n";
    dpknapsack(prices, n, budget);

    return 0;
}

int uniquePaths(int m, int n) {
    // dp[j] = number of ways to reach current cell in column j
    int dp[n];

    // First row: only one way (move right)
    for (int j = 0; j < n; j++) {
        dp[j] = 1;
    }

    // Process remaining rows
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[j] = dp[j] + dp[j - 1];
        }
    }

    return dp[n - 1];
}
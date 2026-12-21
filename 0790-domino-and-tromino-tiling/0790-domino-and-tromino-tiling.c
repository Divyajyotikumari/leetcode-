int numTilings(int n) {
    const int MOD = 1000000007;

    if (n == 0 || n == 1) {
        return 1;
    }
    if (n == 2) {
        return 2;
    }

    long long dp0 = 1; // dp[i - 3]
    long long dp1 = 1; // dp[i - 2]
    long long dp2 = 2; // dp[i - 1]

    for (int i = 3; i <= n; i++) {
        long long curr = (2 * dp2 + dp0) % MOD;
        dp0 = dp1;
        dp1 = dp2;
        dp2 = curr;
    }

    return (int)dp2;
}

int minDistance(char* word1, char* word2) {
    int m = strlen(word1);
    int n = strlen(word2);

    int dp[m + 1][n + 1];

    // Convert empty word1 to word2
    for (int j = 0; j <= n; j++) {
        dp[0][j] = j;
    }

    // Convert word1 to empty word2
    for (int i = 0; i <= m; i++) {
        dp[i][0] = i;
    }

    // Fill DP table
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {

            if (word1[i - 1] == word2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                int insert = dp[i][j - 1];
                int delete = dp[i - 1][j];
                int replace = dp[i - 1][j - 1];

                int min = insert;

                if (delete < min)
                    min = delete;

                if (replace < min)
                    min = replace;

                dp[i][j] = 1 + min;
            }
        }
    }

    return dp[m][n];
}
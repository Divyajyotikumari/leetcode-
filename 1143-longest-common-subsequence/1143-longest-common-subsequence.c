#include <stdlib.h>
#include <string.h>

int longestCommonSubsequence(char* text1, char* text2) {
    int m = (int)strlen(text1);
    int n = (int)strlen(text2);

    // Ensure text2 is the shorter string to minimize space usage
    if (n > m) {
        char* tmpStr = text1;
        text1 = text2;
        text2 = tmpStr;
        int tmpLen = m;
        m = n;
        n = tmpLen;
    }

    int* dp = (int*)calloc((size_t)(n + 1), sizeof(int));
    if (!dp) {
        return 0;
    }

    for (int i = 1; i <= m; i++) {
        int prevDiag = 0; // stores dp[i-1][j-1]
        for (int j = 1; j <= n; j++) {
            int temp = dp[j]; // save dp[i-1][j] before overwriting
            if (text1[i - 1] == text2[j - 1]) {
                dp[j] = prevDiag + 1;
            } else if (dp[j - 1] > dp[j]) {
                dp[j] = dp[j - 1];
            }
            prevDiag = temp;
        }
    }

    int ans = dp[n];
    free(dp);
    return ans;
}

#include <stdlib.h>
#include <string.h>

char* minWindow(char* s, char* t) {
    int need[128] = {0};
    int have[128] = {0};

    int n = strlen(s);
    int m = strlen(t);

    if (m > n)
        return "";

    // Count characters required from t
    for (int i = 0; i < m; i++)
        need[(unsigned char)t[i]]++;

    int left = 0;
    int count = 0;

    int minLen = n + 1;
    int start = 0;

    for (int right = 0; right < n; right++) {
        char c = s[right];
        have[(unsigned char)c]++;

        // Character is useful and within required frequency
        if (have[(unsigned char)c] <= need[(unsigned char)c])
            count++;

        // Window contains all characters of t
        while (count == m) {
            int len = right - left + 1;

            if (len < minLen) {
                minLen = len;
                start = left;
            }

            char leftChar = s[left];
            have[(unsigned char)leftChar]--;

            if (have[(unsigned char)leftChar] < 
                need[(unsigned char)leftChar])
                count--;

            left++;
        }
    }

    // No valid window
    if (minLen == n + 1)
        return "";

    // Create answer
    char *ans = (char *)malloc((minLen + 1) * sizeof(char));

    for (int i = 0; i < minLen; i++)
        ans[i] = s[start + i];

    ans[minLen] = '\0';

    return ans;
}
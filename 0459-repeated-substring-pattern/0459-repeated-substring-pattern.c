
#include <stdbool.h>
#include <string.h>

bool repeatedSubstringPattern(char* s) {
    int n = strlen(s);

    for (int len = 1; len <= n / 2; len++) {
        if (n % len == 0) {
            int i;

            for (i = len; i < n; i++) {
                if (s[i] != s[i % len]) {
                    break;
                }
            }

            if (i == n) {
                return true;
            }
        }
    }

    return false;
}

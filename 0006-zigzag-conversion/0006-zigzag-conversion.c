#include <stdlib.h>
#include <string.h>

char* convert(char* s, int numRows) {
    int len = (int)strlen(s);
    char* res = (char*)malloc((size_t)len + 1);

    if (numRows == 1 || numRows >= len) {
        memcpy(res, s, (size_t)len + 1);
        return res;
    }

    int cycleLen = 2 * numRows - 2;
    int pos = 0;

    for (int r = 0; r < numRows; r++) {
        for (int i = r; i < len; i += cycleLen) {
            res[pos++] = s[i];
            int diag = i + cycleLen - 2 * r;
            if (r > 0 && r < numRows - 1 && diag < len) {
                res[pos++] = s[diag];
            }
        }
    }

    res[pos] = '\0';
    return res;
}

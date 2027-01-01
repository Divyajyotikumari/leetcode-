#include <stdbool.h>

bool isIsomorphic(char* s, char* t) {
    int mapST[256] = {0};
    int mapTS[256] = {0};

    for (int i = 0; s[i] != '\0' && t[i] != '\0'; i++) {
        unsigned char c1 = (unsigned char)s[i];
        unsigned char c2 = (unsigned char)t[i];

        if (mapST[c1] == 0 && mapTS[c2] == 0) {
            // Store i + 1 so 0 remains the "unseen" sentinel
            mapST[c1] = i + 1;
            mapTS[c2] = i + 1;
        } else if (mapST[c1] != mapTS[c2]) {
            return false;
        }
    }

    return true;
}

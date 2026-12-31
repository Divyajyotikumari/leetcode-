#include <stdlib.h>

char* intToRoman(int num) {
    static const int values[] = {
        1000, 900, 500, 400,
        100,  90,  50,  40,
        10,   9,   5,   4,
        1
    };
    static const char* symbols[] = {
        "M",  "CM", "D",  "CD",
        "C",  "XC", "L",  "XL",
        "X",  "IX", "V",  "IV",
        "I"
    };

    char* result = (char*)malloc(16 * sizeof(char));
    int pos = 0;

    for (int i = 0; i < 13 && num > 0; i++) {
        while (num >= values[i]) {
            const char* s = symbols[i];
            while (*s) {
                result[pos++] = *s++;
            }
            num -= values[i];
        }
    }

    result[pos] = '\0';
    return result;
}

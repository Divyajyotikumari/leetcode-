
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

bool isPalindrome(char* s) {

    int left = 0;
    int right = strlen(s) - 1;

    while (left < right) {

        // Skip non-alphanumeric characters from left
        while (left < right && !isalnum((unsigned char)s[left])) {
            left++;
        }

        // Skip non-alphanumeric characters from right
        while (left < right && !isalnum((unsigned char)s[right])) {
            right--;
        }

        // Compare characters ignoring case
        if (tolower((unsigned char)s[left]) !=
            tolower((unsigned char)s[right])) {
            return false;
        }

        left++;
        right--;
    }

    return true;
}

#include <stdbool.h>

bool canConstruct(char* ransomNote, char* magazine) {
    int count[26] = {0};

    // Count available letters in magazine
    for (int i = 0; magazine[i] != '\0'; i++) {
        count[magazine[i] - 'a']++;
    }

    // Consume letters needed for ransomNote
    for (int i = 0; ransomNote[i] != '\0'; i++) {
        int idx = ransomNote[i] - 'a';
        if (count[idx] == 0) {
            return false;
        }
        count[idx]--;
    }

    return true;
}

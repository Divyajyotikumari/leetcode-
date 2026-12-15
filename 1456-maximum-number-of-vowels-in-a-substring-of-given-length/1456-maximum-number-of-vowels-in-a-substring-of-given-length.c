int isVowel(char ch) {
    return ch == 'a' || ch == 'e' || ch == 'i' ||
           ch == 'o' || ch == 'u';
}

int maxVowels(char* s, int k) {
    int count = 0;
    int maxCount = 0;

    // Count vowels in the first window
    for (int i = 0; i < k; i++) {
        if (isVowel(s[i])) {
            count++;
        }
    }

    maxCount = count;

    // Slide the window
    for (int i = k; s[i] != '\0'; i++) {
        if (isVowel(s[i])) {
            count++;
        }

        if (isVowel(s[i - k])) {
            count--;
        }

        if (count > maxCount) {
            maxCount = count;
        }

        if (maxCount == k) {
            return k;
        }
    }

    return maxCount;
}
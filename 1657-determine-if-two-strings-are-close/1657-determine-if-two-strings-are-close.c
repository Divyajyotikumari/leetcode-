
bool closeStrings(char* word1, char* word2) {
    int freq1[26] = {0};
    int freq2[26] = {0};

    // Count frequency of each character
    for (int i = 0; word1[i] != '\0'; i++) {
        freq1[word1[i] - 'a']++;
    }

    for (int i = 0; word2[i] != '\0'; i++) {
        freq2[word2[i] - 'a']++;
    }

    // Check whether both strings contain the same characters
    for (int i = 0; i < 26; i++) {
        if ((freq1[i] == 0) != (freq2[i] == 0)) {
            return false;
        }
    }

    // Sort both frequency arrays
    for (int i = 0; i < 26; i++) {
        for (int j = i + 1; j < 26; j++) {
            if (freq1[i] > freq1[j]) {
                int temp = freq1[i];
                freq1[i] = freq1[j];
                freq1[j] = temp;
            }

            if (freq2[i] > freq2[j]) {
                int temp = freq2[i];
                freq2[i] = freq2[j];
                freq2[j] = temp;
            }
        }
    }

    // Compare sorted frequencies
    for (int i = 0; i < 26; i++) {
        if (freq1[i] != freq2[i]) {
            return false;
        }
    }

    return true;
}

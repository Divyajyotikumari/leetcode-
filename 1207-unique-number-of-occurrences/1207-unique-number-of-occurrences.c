
bool uniqueOccurrences(int* arr, int arrSize) {
    int count[2001] = {0};
    int freq[1001] = {0};

    // Count occurrences of each number
    for (int i = 0; i < arrSize; i++) {
        count[arr[i] + 1000]++;
    }

    // Check whether occurrence counts are unique
    for (int i = 0; i < 2001; i++) {
        if (count[i] > 0) {
            if (freq[count[i]] > 0) {
                return false;
            }
            freq[count[i]]++;
        }
    }

    return true;
}

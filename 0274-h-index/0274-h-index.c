int hIndex(int* citations, int citationsSize) {
    int count[citationsSize + 1];
    for (int i = 0; i <= citationsSize; i++) {
        count[i] = 0;
    }

    for (int i = 0; i < citationsSize; i++) {
        if (citations[i] >= citationsSize) {
            count[citationsSize]++;
        } else {
            count[citations[i]]++;
        }
    }

    int papers = 0;
    for (int i = citationsSize; i >= 0; i--) {
        papers += count[i];
        if (papers >= i) {
            return i;
        }
    }

    return 0;
}

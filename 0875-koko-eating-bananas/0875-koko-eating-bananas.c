int minEatingSpeed(int* piles, int pilesSize, int h) {
    int maxPile = 0;
    for (int i = 0; i < pilesSize; i++) {
        if (piles[i] > maxPile) {
            maxPile = piles[i];
        }
    }

    int left = 1;
    int right = maxPile;

    while (left < right) {
        int mid = left + (right - left) / 2;
        long long hours = 0;

        for (int i = 0; i < pilesSize; i++) {
            // ceil(piles[i] / mid)
            hours += (piles[i] + (long long)mid - 1) / mid;
            if (hours > h) {
                break; // Early exit once we already exceed h
            }
        }

        if (hours <= h) {
            right = mid; // mid works, try a smaller speed
        } else {
            left = mid + 1; // mid is too slow, need a higher speed
        }
    }

    return left;
}

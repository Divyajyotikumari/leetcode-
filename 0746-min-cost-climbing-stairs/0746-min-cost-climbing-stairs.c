int minCostClimbingStairs(int* cost, int costSize) {
    int prev2 = 0; // min cost to reach step i - 2
    int prev1 = 0; // min cost to reach step i - 1

    for (int i = 2; i <= costSize; i++) {
        int takeOne = prev1 + cost[i - 1];
        int takeTwo = prev2 + cost[i - 2];
        int curr = (takeOne < takeTwo) ? takeOne : takeTwo;

        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}

int rob(int* nums, int numsSize) {
    int prev2 = 0; // max money up to house i - 2
    int prev1 = 0; // max money up to house i - 1

    for (int i = 0; i < numsSize; i++) {
        int robCurrent = prev2 + nums[i];
        int skipCurrent = prev1;
        int curr = (robCurrent > skipCurrent) ? robCurrent : skipCurrent;

        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}

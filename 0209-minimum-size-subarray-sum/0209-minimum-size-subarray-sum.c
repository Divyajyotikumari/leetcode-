int minSubArrayLen(int target, int* nums, int numsSize) {
    int left = 0;
    long long sum = 0; // Use long long to prevent overflow when summing up to target (<= 10^9)
    int minLen = numsSize + 1;

    for (int right = 0; right < numsSize; right++) {
        sum += nums[right];

        while (sum >= target) {
            int currentLen = right - left + 1;
            if (currentLen < minLen) {
                minLen = currentLen;
            }
            sum -= nums[left];
            left++;
        }
    }

    return (minLen == numsSize + 1) ? 0 : minLen;
}


int pivotIndex(int* nums, int numsSize) {
    int totalSum = 0;
    int leftSum = 0;

    // Calculate the total sum
    for (int i = 0; i < numsSize; i++) {
        totalSum += nums[i];
    }

    // Find the pivot index
    for (int i = 0; i < numsSize; i++) {
        int rightSum = totalSum - leftSum - nums[i];

        if (leftSum == rightSum) {
            return i;
        }

        leftSum += nums[i];
    }

    return -1;
}

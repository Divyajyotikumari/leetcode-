int removeDuplicates(int* nums, int numsSize) {
    if (numsSize <= 2)
        return numsSize;

    int k = 2;

    for (int i = 2; i < numsSize; i++) {
        // Allow the current number only if
        // it is different from the element 2 positions before
        if (nums[i] != nums[k - 2]) {
            nums[k] = nums[i];
            k++;
        }
    }

    return k;
}
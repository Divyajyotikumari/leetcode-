/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* plusOne(int* digits, int digitsSize, int* returnSize) {
    // Allocate memory for result
    int* result = (int*)malloc((digitsSize + 1) * sizeof(int));

    // Start from the last digit
    for (int i = digitsSize - 1; i >= 0; i--) {
        if (digits[i] < 9) {
            // No carry needed
            digits[i]++;

            // Copy digits to result
            for (int j = 0; j < digitsSize; j++) {
                result[j] = digits[j];
            }

            *returnSize = digitsSize;
            return result;
        }

        // Current digit is 9, so it becomes 0
        digits[i] = 0;
    }

    // All digits were 9, e.g. [9,9,9] -> [1,0,0,0]
    result[0] = 1;

    for (int i = 1; i <= digitsSize; i++) {
        result[i] = 0;
    }

    *returnSize = digitsSize + 1;
    return result;
}
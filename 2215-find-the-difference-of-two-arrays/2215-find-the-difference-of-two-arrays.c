
int** findDifference(int* nums1, int nums1Size, int* nums2, int nums2Size, int* returnSize, int** returnColumnSizes) {

    int** answer = (int**)malloc(2 * sizeof(int*));
    returnColumnSizes[0] = (int*)malloc(2 * sizeof(int));

    int count1 = 0, count2 = 0;

    answer[0] = (int*)malloc(nums1Size * sizeof(int));
    answer[1] = (int*)malloc(nums2Size * sizeof(int));

    // Find distinct elements in nums1 not present in nums2
    for (int i = 0; i < nums1Size; i++) {
        int found = 0;

        for (int j = 0; j < nums2Size; j++) {
            if (nums1[i] == nums2[j]) {
                found = 1;
                break;
            }
        }

        if (!found) {
            int duplicate = 0;

            for (int k = 0; k < count1; k++) {
                if (answer[0][k] == nums1[i]) {
                    duplicate = 1;
                    break;
                }
            }

            if (!duplicate) {
                answer[0][count1++] = nums1[i];
            }
        }
    }

    // Find distinct elements in nums2 not present in nums1
    for (int i = 0; i < nums2Size; i++) {
        int found = 0;

        for (int j = 0; j < nums1Size; j++) {
            if (nums2[i] == nums1[j]) {
                found = 1;
                break;
            }
        }

        if (!found) {
            int duplicate = 0;

            for (int k = 0; k < count2; k++) {
                if (answer[1][k] == nums2[i]) {
                    duplicate = 1;
                    break;
                }
            }

            if (!duplicate) {
                answer[1][count2++] = nums2[i];
            }
        }
    }

    *returnSize = 2;

    returnColumnSizes[0][0] = count1;
    returnColumnSizes[0][1] = count2;

    // Allocate column sizes correctly
    *returnColumnSizes = (int*)malloc(2 * sizeof(int));
    (*returnColumnSizes)[0] = count1;
    (*returnColumnSizes)[1] = count2;

    return answer;
}

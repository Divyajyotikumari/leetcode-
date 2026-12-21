/** 
 * Forward declaration of guess API.
 * @param  num   your guess
 * @return       -1 if num is higher than the picked number
 *                1 if num is lower than the picked number
 *                otherwise return 0
 */
int guess(int num);

int guessNumber(int n) {
    int left = 1;
    int right = n;

    while (left <= right) {
        // Prevents integer overflow compared to (left + right) / 2
        int mid = left + (right - left) / 2;
        int res = guess(mid);

        if (res == 0) {
            return mid;
        } else if (res < 0) {
            // mid is higher than pick, search the left half
            right = mid - 1;
        } else {
            // mid is lower than pick, search the right half
            left = mid + 1;
        }
    }

    return -1;
}

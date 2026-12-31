#include <stdlib.h>
#include <string.h>

char** fullJustify(char** words, int wordsSize, int maxWidth, int* returnSize) {
    char** result = (char**)malloc(wordsSize * sizeof(char*));
    int count = 0;
    int i = 0;

    while (i < wordsSize) {
        int j = i;
        int totalLength = 0;

        // Find how many words can fit in this line
        while (j < wordsSize) {
            int wordLen = strlen(words[j]);

            if (totalLength + wordLen + (j - i) > maxWidth)
                break;

            totalLength += wordLen;
            j++;
        }

        int numWords = j - i;
        int spaces = maxWidth - totalLength;

        // Allocate memory for the line
        result[count] = (char*)malloc((maxWidth + 1) * sizeof(char));
        int pos = 0;

        // Last line OR line containing only one word
        if (j == wordsSize || numWords == 1) {
            for (int k = i; k < j; k++) {
                int len = strlen(words[k]);

                strcpy(result[count] + pos, words[k]);
                pos += len;

                if (k < j - 1) {
                    result[count][pos++] = ' ';
                }
            }

            // Add spaces at the end
            while (pos < maxWidth) {
                result[count][pos++] = ' ';
            }
        }
        else {
            // Normal fully justified line
            int gaps = numWords - 1;
            int spaceEach = spaces / gaps;
            int extra = spaces % gaps;

            for (int k = i; k < j; k++) {
                int len = strlen(words[k]);

                strcpy(result[count] + pos, words[k]);
                pos += len;

                if (k < j - 1) {
                    int spaceCount = spaceEach;

                    // Extra spaces go to the left gaps
                    if (k - i < extra)
                        spaceCount++;

                    for (int s = 0; s < spaceCount; s++) {
                        result[count][pos++] = ' ';
                    }
                }
            }
        }

        result[count][pos] = '\0';

        count++;
        i = j;
    }

    *returnSize = count;
    return result;
}
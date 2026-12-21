#include <stdlib.h>

static int cmpIntervalEnd(const void* a, const void* b) {
    const int* const* ia = (const int* const*)a;
    const int* const* ib = (const int* const*)b;
    int endA = (*ia)[1];
    int endB = (*ib)[1];
    if (endA != endB) {
        return (endA > endB) - (endA < endB);
    }
    return ((*ia)[0] > (*ib)[0]) - ((*ia)[0] < (*ib)[0]);
}

int eraseOverlapIntervals(int** intervals, int intervalsSize, int* intervalsColSize) {
    if (intervalsSize <= 1) {
        return 0;
    }

    qsort(intervals, (size_t)intervalsSize, sizeof(int*), cmpIntervalEnd);

    int removals = 0;
    int prevEnd = intervals[0][1];

    for (int i = 1; i < intervalsSize; i++) {
        int start = intervals[i][0];
        int end = intervals[i][1];

        if (start < prevEnd) {
            // Overlap: remove this interval and keep prevEnd (the smaller end time)
            removals++;
        } else {
            prevEnd = end;
        }
    }

    return removals;
}

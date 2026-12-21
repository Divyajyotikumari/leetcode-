#include <stdlib.h>

static int cmpEnd(const void* a, const void* b) {
    const int* const* pa = (const int* const*)a;
    const int* const* pb = (const int* const*)b;
    int endA = (*pa)[1];
    int endB = (*pb)[1];
    // Comparison avoids signed integer overflow (e.g., INT_MIN vs INT_MAX)
    return (endA > endB) - (endA < endB);
}

int findMinArrowShots(int** points, int pointsSize, int* pointsColSize) {
    if (pointsSize == 0) {
        return 0;
    }

    qsort(points, (size_t)pointsSize, sizeof(int*), cmpEnd);

    int arrows = 1;
    int arrowPos = points[0][1];

    for (int i = 1; i < pointsSize; i++) {
        // Since x_start <= x <= x_end bursts the balloon, touching at the endpoint is fine
        if (points[i][0] > arrowPos) {
            arrows++;
            arrowPos = points[i][1];
        }
    }

    return arrows;
}

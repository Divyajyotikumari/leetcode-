#include <stdlib.h>

static void heapPush(int* heap, int* size, int val) {
    int i = (*size)++;
    heap[i] = val;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap[parent] <= heap[i]) {
            break;
        }
        int tmp = heap[parent];
        heap[parent] = heap[i];
        heap[i] = tmp;
        i = parent;
    }
}

static int heapPop(int* heap, int* size) {
    int top = heap[0];
    heap[0] = heap[--(*size)];
    int i = 0;
    while (1) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;
        if (left < *size && heap[left] < heap[smallest]) {
            smallest = left;
        }
        if (right < *size && heap[right] < heap[smallest]) {
            smallest = right;
        }
        if (smallest == i) {
            break;
        }
        int tmp = heap[i];
        heap[i] = heap[smallest];
        heap[smallest] = tmp;
        i = smallest;
    }
    return top;
}

long long totalCost(int* costs, int costsSize, int k, int candidates) {
    int* leftHeap = (int*)malloc((size_t)(candidates + 1) * sizeof(int));
    int* rightHeap = (int*)malloc((size_t)(candidates + 1) * sizeof(int));
    if (!leftHeap || !rightHeap) {
        free(leftHeap);
        free(rightHeap);
        return 0;
    }

    int leftSize = 0;
    int rightSize = 0;
    int left = 0;
    int right = costsSize - 1;

    // Fill initial left and right candidate pools without overlapping
    while (leftSize < candidates && left <= right) {
        heapPush(leftHeap, &leftSize, costs[left++]);
    }
    while (rightSize < candidates && left <= right) {
        heapPush(rightHeap, &rightSize, costs[right--]);
    }

    long long total = 0;

    for (int session = 0; session < k; session++) {
        // Choose from leftHeap if rightHeap is empty, or if leftHeap's min <= rightHeap's min
        // Using <= automatically breaks ties by choosing the smaller index (left side)
        if (rightSize == 0 || (leftSize > 0 && leftHeap[0] <= rightHeap[0])) {
            total += heapPop(leftHeap, &leftSize);
            if (left <= right) {
                heapPush(leftHeap, &leftSize, costs[left++]);
            }
        } else {
            total += heapPop(rightHeap, &rightSize);
            if (left <= right) {
                heapPush(rightHeap, &rightSize, costs[right--]);
            }
        }
    }

    free(leftHeap);
    free(rightHeap);
    return total;
}

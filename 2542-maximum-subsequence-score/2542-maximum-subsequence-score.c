#include <stdlib.h>

typedef struct {
    int n1;
    int n2;
} Pair;

static int cmpPairDesc(const void* a, const void* b) {
    const Pair* p1 = (const Pair*)a;
    const Pair* p2 = (const Pair*)b;
    return (p2->n2 > p1->n2) - (p2->n2 < p1->n2);
}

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

long long maxScore(int* nums1, int nums1Size, int* nums2, int nums2Size, int k) {
    int n = nums1Size;
    Pair* pairs = (Pair*)malloc((size_t)n * sizeof(Pair));
    int* heap = (int*)malloc((size_t)(k + 1) * sizeof(int));
    if (!pairs || !heap) {
        free(pairs);
        free(heap);
        return 0;
    }

    for (int i = 0; i < n; i++) {
        pairs[i].n1 = nums1[i];
        pairs[i].n2 = nums2[i];
    }

    qsort(pairs, (size_t)n, sizeof(Pair), cmpPairDesc);

    int heapSize = 0;
    long long sum = 0;
    long long best = 0;

    for (int i = 0; i < n; i++) {
        heapPush(heap, &heapSize, pairs[i].n1);
        sum += pairs[i].n1;

        if (heapSize > k) {
            sum -= heapPop(heap, &heapSize);
        }

        if (heapSize == k) {
            long long score = sum * (long long)pairs[i].n2;
            if (score > best) {
                best = score;
            }
        }
    }

    free(pairs);
    free(heap);
    return best;
}

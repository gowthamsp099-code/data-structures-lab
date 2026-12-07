#include <stdio.h>
#include <stdlib.h>

int* maxSlidingWindow(int* nums, int numsSize, int k, int* returnSize) {
    *returnSize = numsSize - k + 1;
    int* r = (int*)malloc((*returnSize) * sizeof(int));
    int* dq = (int*)malloc(numsSize * sizeof(int)); // stores indices
    int front = 0, back = -1;

    // 1. Process the first window [0 .. k-1]
    for (int i = 0; i < k; i++) {
        while (front <= back && nums[dq[back]] < nums[i]) {
            back--;
        }
        dq[++back] = i;
    }

    // 2. Slide the window
    int i = 0;
    int j = k;
    while (j < numsSize + 1) {
        r[i] = nums[dq[front]];
        i++;

        // Remove indices that are now outside the window [i .. j]
        while (front <= back && dq[front] < i) {
            front++;
        }

        // Guard for the final window flush
        if (j == numsSize) {
            j++;
            continue;
        }

        // Maintain decreasing order in deque, then add j
        while (front <= back && nums[dq[back]] < nums[j]) {
            back--;
        }
        dq[++back] = j;
        j++;
    }

    free(dq);
    return r;
}

int main() {
    int nums[] = {1, 3, -1, -3, 5, 3, 6, 7};
    int numsSize = sizeof(nums) / sizeof(nums[0]);
    int k = 3;
    int returnSize = 0;

    int* result = maxSlidingWindow(nums, numsSize, k, &returnSize);

    printf("Output: ");
    for (int i = 0; i < returnSize; i++) {
        printf("%d ", result[i]);
    }
    printf("\n");

    free(result);
    return 0;
}

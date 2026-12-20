int* rightSideView(struct TreeNode* root, int* returnSize) {
    *returnSize = 0;

    if (root == NULL) {
        return NULL;
    }

    int* result = (int*)malloc(1000 * sizeof(int));

    struct TreeNode* queue[1000];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        int levelSize = rear - front;

        for (int i = 0; i < levelSize; i++) {
            struct TreeNode* current = queue[front++];

            if (i == levelSize - 1) {
                result[(*returnSize)++] = current->val;
            }

            if (current->left != NULL) {
                queue[rear++] = current->left;
            }

            if (current->right != NULL) {
                queue[rear++] = current->right;
            }
        }
    }

    return result;
}
int maxLevelSum(struct TreeNode* root) {
    if (root == NULL) {
        return 0;
    }

    struct TreeNode* queue[10000];
    int front = 0, rear = 0;

    queue[rear++] = root;

    int level = 0;
    int maxSum = INT_MIN;
    int answer = 1;

    while (front < rear) {
        level++;

        int levelSize = rear - front;
        int sum = 0;

        for (int i = 0; i < levelSize; i++) {
            struct TreeNode* current = queue[front++];

            sum += current->val;

            if (current->left != NULL) {
                queue[rear++] = current->left;
            }

            if (current->right != NULL) {
                queue[rear++] = current->right;
            }
        }

        if (sum > maxSum) {
            maxSum = sum;
            answer = level;
        }
    }

    return answer;
}
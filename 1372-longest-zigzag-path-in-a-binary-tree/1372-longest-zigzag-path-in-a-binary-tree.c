
int maxLen = 0;

void dfs(struct TreeNode* root, int left, int right) {

    if (root == NULL) {
        return;
    }

    // Update maximum ZigZag length
    if (left > maxLen) {
        maxLen = left;
    }

    if (right > maxLen) {
        maxLen = right;
    }

    // Move left: next direction must be right
    dfs(root->left, right + 1, 0);

    // Move right: next direction must be left
    dfs(root->right, 0, left + 1);
}

int longestZigZag(struct TreeNode* root) {

    maxLen = 0;

    if (root == NULL) {
        return 0;
    }

    dfs(root, 0, 0);

    return maxLen;
}

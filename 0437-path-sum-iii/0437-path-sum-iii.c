
int countPaths(struct TreeNode* root, long long targetSum) {

    if (root == NULL) {
        return 0;
    }

    int count = 0;

    // Check paths starting from current node
    if (root->val == targetSum) {
        count++;
    }

    // Continue searching in left and right subtrees
    count += countPaths(root->left, targetSum - root->val);
    count += countPaths(root->right, targetSum - root->val);

    return count;
}

int pathSum(struct TreeNode* root, int targetSum) {

    if (root == NULL) {
        return 0;
    }

    // Count paths starting from current root
    int count = countPaths(root, targetSum);

    // Count paths starting from left subtree
    count += pathSum(root->left, targetSum);

    // Count paths starting from right subtree
    count += pathSum(root->right, targetSum);

    return count;
}

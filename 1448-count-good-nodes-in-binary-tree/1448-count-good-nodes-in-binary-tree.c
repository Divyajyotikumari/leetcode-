
int countGood(struct TreeNode* root, int maxVal) {

    // Base condition
    if (root == NULL) {
        return 0;
    }

    int count = 0;

    // Check whether current node is good
    if (root->val >= maxVal) {
        count = 1;
        maxVal = root->val;
    }

    // Recursively count good nodes
    count += countGood(root->left, maxVal);
    count += countGood(root->right, maxVal);

    return count;
}

int goodNodes(struct TreeNode* root) {

    if (root == NULL) {
        return 0;
    }

    return countGood(root, root->val);
}

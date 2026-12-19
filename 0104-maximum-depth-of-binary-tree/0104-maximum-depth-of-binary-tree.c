int maxDepth(struct TreeNode* root) {

    // Base condition
    if (root == NULL)
        return 0;

    // Find the depth of left subtree
    int leftDepth = maxDepth(root->left);

    // Find the depth of right subtree
    int rightDepth = maxDepth(root->right);

    // Return maximum depth
    return (leftDepth > rightDepth ? leftDepth : rightDepth) + 1;
}
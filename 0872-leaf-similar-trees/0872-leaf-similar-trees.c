
void getLeaves(struct TreeNode* root, int leaves[], int* count) {

    // Base condition
    if (root == NULL) {
        return;
    }

    // Check if current node is a leaf
    if (root->left == NULL && root->right == NULL) {
        leaves[(*count)++] = root->val;
        return;
    }

    // Traverse left subtree first
    getLeaves(root->left, leaves, count);

    // Traverse right subtree
    getLeaves(root->right, leaves, count);
}

bool leafSimilar(struct TreeNode* root1, struct TreeNode* root2) {

    int leaves1[200];
    int leaves2[200];

    int count1 = 0;
    int count2 = 0;

    // Store leaf values of both trees
    getLeaves(root1, leaves1, &count1);
    getLeaves(root2, leaves2, &count2);

    // Check if number of leaves is equal
    if (count1 != count2) {
        return false;
    }

    // Compare leaf sequences
    for (int i = 0; i < count1; i++) {
        if (leaves1[i] != leaves2[i]) {
            return false;
        }
    }

    return true;
}

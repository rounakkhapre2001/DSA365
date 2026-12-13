class Solution {
    int dfs(TreeNode* node, bool isLeft) {
        if (!node) {
            return 0;
        }
        int sum = 0;
        if (isLeft && !node->left && !node->right) {
            sum += node->val;
        }
        return sum + dfs(node->left, true) + dfs(node->right, false);
    }

public:
    int sumOfLeftLeaves(TreeNode* root) {
        return dfs(root, false);
    }
};
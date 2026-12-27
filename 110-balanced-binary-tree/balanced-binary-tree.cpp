/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 * right(right) {}
 * };
 */
class Solution {
public:
    int solve(TreeNode* root) {
        if (root == nullptr)
            return 0;
        int left = solve(root->left);
        int right = solve(root->right);
        if (abs(left - right) > 1 || left <= -1e9 || right <= -1e9)
            return -1e9;
        return 1 + max(left, right);
    }
    bool isBalanced(TreeNode* root) {
        int ans = solve(root);
        if (ans < 0)
            return false;
        return true;
    }
};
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
    int widthOfBinaryTree(TreeNode* root) {
        queue<pair<TreeNode*, long long>> q;
        q.push({root, 0});
        long long maxi = INT_MIN;
        while (!q.empty()) {
            int size = q.size();
            long long leftval = 0, rightval = 0;
            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front().first;
                long long indx = q.front().second;
                q.pop();
                if (i == 0) {
                    leftval = indx;
                }
                if (i == size - 1) {
                    rightval = indx;
                }
                long long newindx = indx - leftval;
                if (node->left) {
                    q.push({node->left, 2 * newindx + 1});
                }
                if (node->right) {
                    q.push({node->right, 2 * newindx + 2});
                }
            }
            maxi = max(maxi, rightval - leftval + 1);
        }
        return maxi;
    }
};
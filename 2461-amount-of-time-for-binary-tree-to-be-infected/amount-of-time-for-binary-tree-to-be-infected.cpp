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
    TreeNode* target;
    void mapping(TreeNode* root, map<TreeNode*, TreeNode*>& mp, int start) {
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            int n = q.size();
            for (int i = 0; i < n; i++) {
                TreeNode* node = q.front();
                q.pop();
                if (node->val == start)
                    target = node;
                if (node->left) {
                    mp[node->left] = node;
                    q.push(node->left);
                }
                if (node->right) {
                    mp[node->right] = node;
                    q.push(node->right);
                }
            }
        }
    }
    int amountOfTime(TreeNode* root, int start) {
        queue<TreeNode*> q;
        map<TreeNode*, TreeNode*> mp;
        map<TreeNode*, bool> vis;
        mapping(root, mp, start);
        vis[target] = 1;
        q.push(target);
        vector<int> ans;
        int level = 0;
        while (!q.empty()) {
            int n = q.size();
            level++;
            for (int i = 0; i < n; i++) {
                TreeNode* node = q.front();
                q.pop();
                if (node->left != nullptr && !vis[node->left]) {
                    vis[node->left] = 1;
                    q.push(node->left);
                }
                if (node->right != nullptr && !vis[node->right]) {
                    vis[node->right] = 1;
                    q.push(node->right);
                }
                if (mp[node] && !vis[mp[node]]) {
                    vis[mp[node]] = 1;
                    q.push(mp[node]);
                }
            }
        }
        return level - 1;
    }
};
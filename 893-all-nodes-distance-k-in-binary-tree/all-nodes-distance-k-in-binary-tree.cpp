/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Solution {
public:
    void mapping(TreeNode* root, map<TreeNode*, TreeNode*>& mp) {
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            int n = q.size();
            for (int i = 0; i < n; i++) {
                TreeNode* node = q.front();
                q.pop();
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
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        queue<TreeNode*> q;
        map<TreeNode*, TreeNode*> mp;
        map<TreeNode*, bool> vis;
        q.push(target);
        vis[target] = 1;
        mapping(root, mp);
        vector<int> ans;
        int level = 0;
        while (!q.empty()) {
            int n = q.size();
            if (level == k)
                break;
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
        while (!q.empty()) {
            ans.push_back(q.front()->val);
            q.pop();
        }
        return ans;
    }
};
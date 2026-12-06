class Solution {
public:
    vector<int> vis;
    void solve(vector<int> adj[], int node) {
        vis[node] = 1;
        for (auto it : adj[node]) {
            if (!vis[it])
                solve(adj, it);
        }
    }
    int findCircleNum(vector<vector<int>>& arr) {
        int n = arr.size();
        vector<int> adj[n + 1];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (arr[i][j] == 1) {
                    adj[i].push_back(j);
                    adj[j].push_back(i);
                }
            }
        }
        int cnt = 1;
        vis.assign(n + 1, 0);
        solve(adj, 0);
        for (int i = 1; i < n; i++) {
            if (!vis[i]) {
                cnt++;
                solve(adj, i);
            }
        }
        return cnt;
    }
};
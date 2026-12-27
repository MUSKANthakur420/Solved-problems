class Solution {
public:
    vector<int> vis;
    vector<vector<int>> ans;
    vector<int> tlow, tin;
    int timer = 0;
    void dfs(int node, int parent, vector<int> adj[]) {
        vis[node] = 1;
        tlow[node] = tin[node] = timer;
        timer++;
        for (auto it : adj[node]) {
            if (it == parent)
                continue;
            if (!vis[it]) {
                dfs(it, node, adj);
                tlow[node] = min(tlow[node], tlow[it]);
                if (tlow[it] > tin[node]) {
                    ans.push_back({node, it});
                }
            } else {
                tlow[node] = min(tlow[node], tlow[it]);
            }
        }
    }
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& c) {
        vector<int> adj[n + 1];
        vis.assign(n, 0);
        tlow.assign(n, 0);
        tin.assign(n, 0);
        for (auto it : c) {
            adj[it[0]].push_back(it[1]);
            adj[it[1]].push_back(it[0]);
        }
        dfs(0, -1, adj);
        return ans;
    }
};
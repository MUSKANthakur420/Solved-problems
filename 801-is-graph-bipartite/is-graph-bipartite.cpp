class Solution {
public:
    vector<int> vis;
    vector<int> col;
    bool solve(int node, int c, vector<vector<int>>& adj) {
        vis[node] = 1;
        col[node] = c;
        for (auto it : adj[node]) {
            if (!vis[it]) {
                if (!solve(it, !c, adj))
                    return false;
            } else if (col[node] == col[it])
                return false;
        }
        return true;
    }
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vis.assign(n + 1, 0);
        col.assign(n + 1, -1);
        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                if (!solve(i, 0, graph))
                    return false;
            }
        }
        return true;
    }
};
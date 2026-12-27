class Solution {
public:
    vector<int> dist, subtree;
    void bfs(int node, int parent, vector<int> adj[]) {
        subtree[node] = 1;
        for (auto it : adj[node]) {
            if (it == parent)
                continue;
            bfs(it, node, adj);
            subtree[node] += subtree[it];
            dist[node] += dist[it] + subtree[it];
        }
    }
    void final(int n, int node, int parent, vector<int> adj[]) {
        for (auto it : adj[node]) {
            if (it == parent)
                continue;
            dist[it] = dist[node] - 2 * subtree[it] + n;
            final(n, it, node, adj);
        }
    }
    vector<int> sumOfDistancesInTree(int n, vector<vector<int>>& edges) {
        subtree.assign(n, 0);
        dist.assign(n, 0);
        vector<int> adj[n + 1];
        for (auto it : edges) {
            adj[it[0]].push_back(it[1]);
            adj[it[1]].push_back(it[0]);
        }
        bfs(0, -1, adj);
        final(n, 0, -1, adj);
        return dist;
    }
};
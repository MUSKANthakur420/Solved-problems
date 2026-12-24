class disjointset {
    vector<int> parent, rank;

public:
    disjointset(int n) {
        parent.resize(n + 1);
        rank.resize(n + 1, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }
    int findupar(int n) {
        if (n == parent[n])
            return n;
        return parent[n] = findupar(parent[n]);
    }
    void unionbyrank(int u, int v) {
        int ulp_u = findupar(u);
        int ulp_v = findupar(v);
        if (ulp_u == ulp_v)
            return;
        if (rank[ulp_u] < rank[ulp_v]) {
            parent[ulp_u] = ulp_v;
        } else if (rank[ulp_v] < rank[ulp_u]) {
            parent[ulp_v] = ulp_u;
        } else if (rank[ulp_u] == rank[ulp_v]) {
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }
    }
};
class Solution {
public:
    vector<vector<int>> vis;
    map<int, int> compval;
    int bfs(int u, int v, vector<vector<int>>& grid, disjointset& ds) {
        queue<pair<int, pair<int, int>>> pq;
        int m = grid.size(), n = grid[0].size();
        pq.push({1, {u, v}});
        int cnt = 1;
        while (!pq.empty()) {
            int t = pq.front().first;
            int i = pq.front().second.first;
            int j = pq.front().second.second;
            pq.pop();
            vector<int> drow = {0, 1, 0, -1};
            vector<int> dcol = {1, 0, -1, 0};
            for (int k = 0; k < 4; k++) {
                int dx = drow[k] + i;
                int dy = dcol[k] + j;
                if (dx >= 0 && dy >= 0 && dx < m && dy < n && !vis[dx][dy] &&
                    grid[dx][dy] == 1) {
                    vis[dx][dy] = 1;
                    cnt++;
                    pq.push({t + 1, {dx, dy}});
                    ds.unionbyrank(dx * n + dy, i * n + j);
                }
            }
        }
        return cnt;
    }
    int largestIsland(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        queue<pair<int, pair<int, int>>> pq;
        disjointset ds(m * n + 1);
        vis.assign(m, vector<int>(n, 0));
        int x = 0;
        for (int i = 0; i < grid.size(); i++) {
            for (int j = 0; j < grid[0].size(); j++) {
                if (grid[i][j] == 1 && !vis[i][j]) {
                    vis[i][j] = 1;
                    compval[ds.findupar(i * n + j)] = bfs(i, j, grid, ds);
                    pq.push({1, {i, j}});
                }
                if (grid[i][j] == 1)
                    x++;
            }
        }
        if (x == (m * n))
            return x;
        int ans = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                set<int> st;
                if (grid[i][j] == 0) {
                    vector<int> drow = {0, 1, 0, -1};
                    vector<int> dcol = {1, 0, -1, 0};
                    int res = 1;
                    for (int k = 0; k < 4; k++) {
                        int dx = drow[k] + i;
                        int dy = dcol[k] + j;
                        if (dx >= 0 && dy >= 0 && dx < m && dy < n &&
                            grid[dx][dy] == 1 &&
                            !st.count(ds.findupar(dx * n + dy))) {
                            res += compval[ds.findupar(dx * n + dy)];
                            st.insert(ds.findupar(dx * n + dy));
                        }
                    }
                    ans = max(ans, res);
                }
            }
        }
        return ans;
    }
};
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        queue<pair<int, pair<int, int>>> pq;
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> vis(m + 1, vector<int>(n + 1, 0));
        bool flag = true;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 2 && !vis[i][j]) {
                    pq.push({0, {i, j}});
                    vis[i][j] = 1;
                }
            }
        }
        int tmax = 0;
        while (!pq.empty()) {
            int t = pq.front().first;
            int i = pq.front().second.first;
            int j = pq.front().second.second;
            pq.pop();
            tmax = max(tmax, t);
            vector<int> drow = {0, 1, 0, -1};
            vector<int> dcol = {-1, 0, 1, 0};
            for (int k = 0; k < 4; k++) {
                int dx = drow[k] + i;
                int dy = dcol[k] + j;
                if (dx >= 0 && dy >= 0 && dx < m && dy < n && !vis[dx][dy] &&
                    grid[dx][dy] != 0) {
                    vis[dx][dy] = 1;
                    pq.push({t + 1, {dx, dy}});
                }
            }
        }
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (!vis[i][j] && grid[i][j] == 1)
                    return -1;
            }
        }
        return tmax;
    }
};
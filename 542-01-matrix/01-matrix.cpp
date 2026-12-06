class Solution {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        vector<vector<int>> dist(m, vector<int>(n, 0));
        priority_queue<pair<int, pair<int, int>>,
                       vector<pair<int, pair<int, int>>>,
                       greater<pair<int, pair<int, int>>>>
            pq;
        vector<vector<int>> vis(m, vector<int>(n, 0));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j] == 0) {
                    vis[i][j] = 1;
                    pq.push({0, {i, j}});
                }
            }
        }
        while (!pq.empty()) {
            int d = pq.top().first;
            int i = pq.top().second.first;
            int j = pq.top().second.second;
            pq.pop();
            vector<int> drow = {0, 1, 0, -1};
            vector<int> dcol = {1, 0, -1, 0};
            for (int k = 0; k < 4; k++) {
                int dx = drow[k] + i;
                int dy = dcol[k] + j;
                if (dx >= 0 && dy >= 0 && dx < m && dy < n &&
                    mat[dx][dy] == 1 && !vis[dx][dy]) {
                    dist[dx][dy] = 1 + d;
                    vis[dx][dy] = 1;
                    pq.push({dist[dx][dy], {dx, dy}});
                }
            }
        }
        return dist;
    }
};
class Solution {
public:
    int trapRainWater(vector<vector<int>>& arr) {
        priority_queue<pair<int, pair<int, int>>,
                       vector<pair<int, pair<int, int>>>,
                       greater<pair<int, pair<int, int>>>>
            pq;
        int m = arr.size(), n = arr[0].size();
        vector<vector<int>> vis(m + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < arr.size(); i++) {
            for (int j = 0; j < arr[0].size(); j++) {
                if (i == 0 || i == m - 1 || j == 0 || j == n - 1) {
                    pq.push({arr[i][j], {i, j}});
                    vis[i][j] = 1;
                }
            }
        }
        int ans = 0;
        while (!pq.empty()) {
            int h = pq.top().first;
            int i = pq.top().second.first;
            int j = pq.top().second.second;
            pq.pop();
            vector<int> drow = {0, 1, 0, -1};
            vector<int> dcol = {-1, 0, 1, 0};
            for (int k = 0; k < 4; k++) {
                int dx = drow[k] + i;
                int dy = dcol[k] + j;
                if (dx >= 0 && dy >= 0 && dx < m && dy < n && !vis[dx][dy]) {
                    int nh = h - arr[dx][dy];
                    if (nh < 0) {
                        vis[dx][dy] = 1;
                        pq.push({arr[dx][dy], {dx, dy}});
                    } else {
                        ans += nh;
                        vis[dx][dy] = 1;
                        pq.push({h, {dx, dy}});
                    }
                }
            }
        }
        return ans;
    }
};
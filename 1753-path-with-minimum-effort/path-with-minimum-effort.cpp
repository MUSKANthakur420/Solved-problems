class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& arr) {
        priority_queue<pair<int, pair<int, int>>,
                       vector<pair<int, pair<int, int>>>,
                       greater<pair<int, pair<int, int>>>>
            pq;
        pq.push({0, {0, 0}});
        int m = arr.size(), n = arr[0].size();
        vector<vector<int>> diff(m, vector<int>(n, 1e9));
        while (!pq.empty()) {
            int d = pq.top().first;
            int i = pq.top().second.first;
            int j = pq.top().second.second;
            pq.pop();
            if (i == m - 1 && j == n - 1)
                return d;
            vector<int> drow = {0, 1, 0, -1};
            vector<int> dcol = {1, 0, -1, 0};
            for (int k = 0; k < 4; k++) {
                int dx = drow[k] + i;
                int dy = dcol[k] + j;
                if (dx >= 0 && dy >= 0 && dx < m && dy < n) {
                    if (max(d, abs(arr[dx][dy] - arr[i][j])) < diff[dx][dy]) {
                        diff[dx][dy] = max(d, abs(arr[dx][dy] - arr[i][j]));
                        pq.push({diff[dx][dy], {dx, dy}});
                    }
                }
            }
        }
        return -1;
    }
};
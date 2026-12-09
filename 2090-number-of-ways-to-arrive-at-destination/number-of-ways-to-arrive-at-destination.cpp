class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        vector<pair<long long, long long>> adj[n + 1];
        for (auto it : roads) {
            adj[it[0]].push_back({it[1], it[2]});
            adj[it[1]].push_back({it[0], it[2]});
        }
        priority_queue<pair<long long, long long>,
                       vector<pair<long long, long long>>,
                       greater<pair<long long, long long>>>
            pq;
        pq.push({0, 0});
        vector<long long> dist(n + 1, 1e13);
        dist[0] = 0;
        vector<long long> ways(n + 1, 0);
        ways[0] = 1;
        const long long mod = 1000000007;
        while (!pq.empty()) {
            long long node = pq.top().second;
            long long cost = pq.top().first;
            pq.pop();
            for (auto it : adj[node]) {
                if (cost + it.second < dist[it.first]) {
                    dist[it.first] = cost + it.second;
                    pq.push({dist[it.first], it.first});
                    ways[it.first] = (ways[node]) % mod;
                } else if ((cost + it.second) == dist[it.first]) {
                    ways[it.first] = (ways[it.first] + ways[node]) % mod;
                }
            }
        }
        return ways[n - 1] % mod;
    }
};
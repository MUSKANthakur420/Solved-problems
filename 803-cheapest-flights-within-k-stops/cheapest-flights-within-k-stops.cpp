class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst,
                          int k) {
        vector<pair<int, int>> adj[n + 1];
        for (auto it : flights) {
            adj[it[0]].push_back({it[1], it[2]});
        }
        queue<pair<int, pair<int, int>>> pq;
        vector<int> dist(n + 1, 1e9);
        dist[src] = 0;
        pq.push({0, {0, src}});
        while (!pq.empty()) {
            int node = pq.front().second.second;
            int stop = pq.front().second.first;
            int cost = pq.front().first;
            pq.pop();
            if (stop > k)
                continue;
            for (auto it : adj[node]) {
                if (cost + it.second < dist[it.first]) {
                    dist[it.first] = cost + it.second;
                    pq.push({dist[it.first], {stop + 1, it.first}});
                }
            }
        }
        return dist[dst] == 1e9 ? -1 : dist[dst];
    }
};
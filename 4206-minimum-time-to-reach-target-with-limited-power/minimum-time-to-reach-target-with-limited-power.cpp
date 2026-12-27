class Solution {
public:
    vector<long long> minTimeMaxPower(int n, vector<vector<int>>& edges,
                                      int power, vector<int>& cost, int src,
                                      int target) {
        vector<pair<long long, long long>> adj[n + 1];
        for (auto it : edges) {
            adj[it[0]].push_back({it[1], it[2]});
        }
        priority_queue<pair<long long, pair<long long, int>>,
                       vector<pair<long long, pair<long long, int>>>,
                       greater<pair<long long, pair<long long, int>>>>
            pq;
        vector<vector<long long>> dist(n + 1, vector<long long>(1002, 1e15));
        pq.push({0, {power, src}});
        dist[src][power] = 0LL;
        long long tmin = -1LL;
        long long pmax = -1LL;
        while (!pq.empty()) {
            long long time = pq.top().first;
            long long p = pq.top().second.first;
            int node = pq.top().second.second;
            pq.pop();
            if (node == target) {
                if (tmin == -1 || time < tmin) {
                    tmin = time;
                    pmax = p;
                } else if (time == tmin) {
                    pmax = max(pmax, p);
                }
            }
            if (p < cost[node])
                continue;
            for (auto [adjnode, t] : adj[node]) {
                if (p >= cost[node] &&
                    (t + time) < dist[adjnode][p - cost[node]]) {
                    dist[adjnode][p - cost[node]] = t + time;
                    pq.push({dist[adjnode][p - cost[node]],
                             {p - cost[node], adjnode}});
                }
            }
        }
        if (tmin == -1)
            return {-1, -1};
        return {tmin, pmax};
    }
};
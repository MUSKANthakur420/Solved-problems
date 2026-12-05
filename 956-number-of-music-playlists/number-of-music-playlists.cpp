#define mod 1000000007
class Solution {
public:
    vector<vector<int>> dp;
    int solve(int n, int size, int goal, int k) {
        if (size == n && goal == 0)
            return 1;
        if (size > n || goal < 0)
            return 0;
        if (dp[size][goal] != -1)
            return dp[size][goal];
        long long repeat = 0;
        if (size > k)
            repeat = 1LL * (size - k) * solve(n, size, goal - 1, k);
        long long newsong = 1LL * (n - size) * solve(n, size + 1, goal - 1, k);
        return dp[size][goal] = (repeat + newsong) % mod;
    }
    int numMusicPlaylists(int n, int goal, int k) {
        dp.assign(n + 1, vector<int>(goal + 1, -1));
        return solve(n, 0, goal, k);
    }
};
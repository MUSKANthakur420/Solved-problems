#define mod 1000000007
class Solution {
public:
    vector<vector<vector<int>>> dp;
    int solve(int indx, int prev, int diff, int k, vector<int>& nums) {
        if (k == 0)
            return 1;
        if (nums.size() - indx < k) {
            return 0;
        }
        if (dp[indx][prev + 1][k] != -1)
            return dp[indx][prev + 1][k];
        long long ans = 0;
        ans = (ans + solve(indx + 1, prev, diff, k, nums)) % mod;
        if (prev == -1 || (nums[indx] - nums[prev]) >= diff)
            ans = (ans + solve(indx + 1, indx, diff, k - 1, nums)) % mod;
        return dp[indx][prev + 1][k] = ans % mod;
    }
    int sumOfPowers(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        set<int> st;
        for (int i = 0; i < nums.size(); i++) {
            for (int j = i + 1; j < nums.size(); j++)
                st.insert((nums[j] - nums[i]));
        }
        long long cnt = 0LL;
        for (auto it : st) {
            dp.assign(
                nums.size() + 1,
                vector<vector<int>>(nums.size() + 1, vector<int>(k + 1, -1)));
            int ans = solve(0, -1, it, k, nums);
            dp.assign(
                nums.size() + 1,
                vector<vector<int>>(nums.size() + 1, vector<int>(k + 1, -1)));
            int res = solve(0, -1, it + 1, k, nums);
            cnt = (cnt + 1LL * it * (ans - res) % mod) % mod;
        }
        return cnt;
    }
};
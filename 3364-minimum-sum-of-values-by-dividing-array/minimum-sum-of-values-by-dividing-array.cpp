class Solution {
public:
    vector<vector<unordered_map<int, int>>> dp;
    int solve(int indx, int j, int mask, vector<int>& nums, vector<int>& val) {
        if (indx == nums.size() && j == val.size())
            return 0;
        if (indx >= nums.size() || j >= val.size())
            return 1e9;
        if (dp[indx][j].count(mask))
            return dp[indx][j][mask];
        int takeand = solve(indx + 1, j, mask & nums[indx], nums, val);
        int notakeand = 1e9;
        if ((mask & nums[indx]) == val[j])
            notakeand =
                nums[indx] + solve(indx + 1, j + 1, (1 << 20) - 1, nums, val);
        return dp[indx][j][mask] = min(takeand, notakeand);
    }
    int minimumValueSum(vector<int>& nums, vector<int>& val) {
        dp.assign(nums.size() + 1, vector<unordered_map<int, int>>(11));
        int ans = solve(0, 0, (1 << 20) - 1, nums, val);
        if (ans == 1e9)
            return -1;
        return ans;
    }
};
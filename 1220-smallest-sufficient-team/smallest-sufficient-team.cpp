class Solution {
public:
    map<string, int> mp;
    vector<vector<int>> choice;
    vector<vector<int>> dp;
    int solve(int indx, int mask, int finalmask, vector<int>& formed) {
        if (mask == finalmask)
            return 0;
        if (indx == formed.size())
            return 1e9;
        if (dp[indx][mask] != -1)
            return dp[indx][mask];
        int notake = solve(indx + 1, mask, finalmask, formed);
        int take = 1 + solve(indx + 1, mask | formed[indx], finalmask, formed);
        if (take < notake)
            choice[indx][mask] = 1;
        return dp[indx][mask] = min(take, notake);
    }
    vector<int> smallestSufficientTeam(vector<string>& skills,
                                       vector<vector<string>>& people) {
        int i = 0;
        for (auto it : skills) {
            mp[it] = i;
            i++;
        }
        vector<int> formed;
        for (int i = 0; i < people.size(); i++) {
            int h = 0;
            for (auto it : people[i]) {
                h |= (1 << mp[it]);
            }
            formed.push_back(h);
        }
        vector<int> res;
        dp.assign(people.size() + 1, vector<int>((1 << 16) - 1, -1));
        choice.assign(people.size() + 1, vector<int>((1 << 16) - 1, 0));
        solve(0, 0, (1 << skills.size()) - 1, formed);
        int m = 0;
        for (int i = 0; i < people.size(); i++) {
            if (choice[i][m]) {
                res.push_back(i);
                m |= formed[i];
            }
            if (m == (1 << skills.size()) - 1)
                break;
        }
        return res;
    }
};
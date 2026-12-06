class Solution {
public:
    vector<vector<string>> ans;
    void solve(map<string, int>& mp, string& bg, string ew,
               vector<string> temp) {
        if (ew == bg) {
            reverse(temp.begin(), temp.end());
            ans.push_back(temp);
            reverse(temp.begin(), temp.end());
            return;
        }
        for (int k = 0; k < ew.size(); k++) {
            int step = mp[ew];
            char org = ew[k];
            for (char ch = 'a'; ch <= 'z'; ch++) {
                ew[k] = ch;
                if (mp.count(ew) && (step == 1 + mp[ew])) {
                    temp.push_back(ew);
                    solve(mp, bg, ew, temp);
                    temp.pop_back();
                }
            }
            ew[k] = org;
        }
    }
    vector<vector<string>> findLadders(string bg, string ew,
                                       vector<string>& wordList) {
        queue<pair<int, string>> pq;
        unordered_set<string> st(wordList.begin(), wordList.end());
        map<string, int> mp;
        pq.push({1, bg});
        st.erase(bg);
        while (!pq.empty()) {
            int step = pq.front().first;
            string form = pq.front().second;
            mp[form] = step;
            pq.pop();
            if (form == ew)
                break;
            for (int k = 0; k < form.size(); k++) {
                char org = form[k];
                for (char ch = 'a'; ch <= 'z'; ch++) {
                    form[k] = ch;
                    if (st.find(form) != st.end()) {
                        st.erase(form);
                        pq.push({1 + step, form});
                    }
                }
                form[k] = org;
            }
        }
        if (mp.find(ew) != mp.end()) {
            vector<string> temp;
            temp.push_back(ew);
            solve(mp, bg, ew, temp);
            return ans;
        }
        return {};
    }
};
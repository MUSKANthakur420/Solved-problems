class Solution {
public:
    int ladderLength(string bg, string ew, vector<string>& wordList) {
        priority_queue<pair<int, string>, vector<pair<int, string>>,
                       greater<pair<int, string>>>
            pq;
        map<string, int> mp;
        map<string, int> vis;
        for (string it : wordList)
            mp[it]++;
        pq.push({0, bg});
        vis[bg] = 1;
        while (!pq.empty()) {
            int st = pq.top().first;
            string form = pq.top().second;
            pq.pop();
            if (form == ew)
                return st + 1;
            for (int k = 0; k < form.size(); k++) {
                char org = form[k];
                for (char ch = 'a'; ch <= 'z'; ch++) {
                    form[k] = ch;
                    if (mp.count(form) && !vis[form]) {
                        vis[form] = 1;
                        pq.push({1 + st, form});
                    }
                }
                form[k] = org;
            }
        }
        return 0;
    }
};
class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        map<char, vector<char>> mpp;

        for (auto it : mappings) {
            mpp[it[0]].push_back(it[1]);
        }

        int i = 0, j = sub.size() - 1;
        while (j < s.size()) {
            bool f = true;
            for (int k = 0; k < sub.size(); k++) {
                bool found = false;
                if (sub[k] == s[i + k]) {
                    continue;
                } else if (mpp.find(sub[k]) != mpp.end()) {
                    for (auto it : mpp[sub[k]]) {
                        if (it == s[i + k]) {
                            found = true;
                            break;
                        }
                    }
                }
                if (found) {
                    continue;
                }
                f = false;
                break;
            }

            if (f) {
                return true;
            }
            j++;
            i++;
        }

        return false;
    }
};
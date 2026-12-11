class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        if (n == 1) {
            // size of s is 1 then just clear this edge case here
            return true;
        }

        if (m < n) {
            return false;
        }

        vector<int> prefix(n, -1), suffix(n, -1);

        int i = 0, j = 0;
        while (j < m && i < n) {
            if (s[i] == t[j]) {
                prefix[i] = j;
                i++;
                j++;
            } else {
                j++;
            }
        }

        i = n - 1, j = m - 1;
        while (j >= 0 && i >= 0) {
            if (s[i] == t[j]) {
                suffix[i] = j;
                i--;
                j--;
            } else {
                j--;
            }
        }

        // check
        for (int i = 0; i < n; i++) {
            if (i == 0) {
                if (suffix[i + 1] > 0) {
                    return true;
                }
            } else if (i == n - 1) {
                if (prefix[i - 1] != -1 && prefix[i - 1] < m - 1) {
                    return true;
                }
            } else {
                if (prefix[i - 1] != -1 && suffix[i + 1] != -1 &&
                    prefix[i - 1] + 1 < suffix[i + 1]) {
                    return true;
                }
            }
        }

        return false;
    }
};
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) {
            return false;
        }

        vector<int> pref_end(n + 1, m + 1);
        pref_end[0] = 0;
        int p = 0;
        for (int i = 0; i < n; ++i) {
            while (p < m && t[p] != s[i]) {
                ++p;
            }
            if (p < m) {
                pref_end[i + 1] = p + 1;
                ++p;
            } else {
                break;
            }
        }
        if (pref_end[n] <= m) {
            return true;
        }
        vector<int> suff_start(n + 1, -1);
        suff_start[n] = m;
        int q = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (q >= 0 && t[q] != s[i]) {
                --q;
            }
            if (q >= 0) {
                suff_start[i] = q;
                --q;
            } else {
                break;
            }
        }

        for (int i = 0; i < n; ++i) {
            if (pref_end[i] <= m && suff_start[i + 1] != -1) {
                if (pref_end[i] < suff_start[i + 1]) {
                    return true;
                }
            }
        }

        return false;
    }
};
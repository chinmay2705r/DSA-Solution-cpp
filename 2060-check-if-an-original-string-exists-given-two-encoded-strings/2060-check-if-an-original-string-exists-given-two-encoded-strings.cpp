    
class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int m = static_cast<int>(s1.size());
        int n = static_cast<int>(s2.size());

        const int OFFSET = 1005;
        unordered_set<long long> visited;

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == m && j == n) {
                return diff == 0;
            }

            long long key = (static_cast<long long>(i) << 32) |
                            (static_cast<long long>(j) << 16) |
                            static_cast<long long>(diff + OFFSET);
            if (visited.count(key)) {
                return false;
            }
            if (i < m && isdigit(static_cast<unsigned char>(s1[i]))) {
                int val = 0;
                for (int k = i; k < m && k < i + 3 && isdigit(static_cast<unsigned char>(s1[k])); ++k) {
                    val = val * 10 + (s1[k] - '0');
                    if (self(self, k + 1, j, diff + val)) {
                        return true;
                    }
                }
                visited.insert(key);
                return false;
            }
            if (j < n && isdigit(static_cast<unsigned char>(s2[j]))) {
                int val = 0;
                for (int k = j; k < n && k < j + 3 && isdigit(static_cast<unsigned char>(s2[k])); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (self(self, i, k + 1, diff - val)) {
                        return true;
                    }
                }
                visited.insert(key);
                return false;
            }

            if (diff == 0) {
                if (i < m && j < n && s1[i] == s2[j]) {
                    if (self(self, i + 1, j + 1, 0)) {
                        return true;
                    }
                }
            } else if (diff > 0) {
                if (j < n && self(self, i, j + 1, diff - 1)) {
                    return true;
                }
            } else {
                if (i < m && self(self, i + 1, j, diff + 1)) {
                    return true;
                }
            }

            visited.insert(key);
            return false;
        };

        return dfs(dfs, 0, 0, 0);
    }
};
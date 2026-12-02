
class Solution {
private:
    vector<int> parent;
    vector<int> sz;

    int find(int i) {
        if (parent[i] == i) {
            return i;
        }
        return parent[i] = find(parent[i]);
    }

    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            if (sz[root_i] < sz[root_j]) {
                swap(root_i, root_j);
            }
            parent[root_j] = root_i;
            sz[root_i] += sz[root_j];
        }
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        sz.assign(n, 1);

        for (const auto& p : pairs) {
            unite(p[0], p[1]);
        }

        vector<vector<int>> comp_indices(n);
        for (int i = 0; i < n; ++i) {
            comp_indices[find(i)].push_back(i);
        }
        string ans(n, ' ');
        for (int i = 0; i < n; ++i) {
            if (comp_indices[i].empty()) continue;

            string chars;
            chars.reserve(comp_indices[i].size());
            for (int idx : comp_indices[i]) {
                chars.push_back(s[idx]);
            }

            sort(chars.begin(), chars.end());

            for (int k = 0; k < comp_indices[i].size(); ++k) {
                ans[comp_indices[i][k]] = chars[k];
            }
        }

        return ans;
    }
};
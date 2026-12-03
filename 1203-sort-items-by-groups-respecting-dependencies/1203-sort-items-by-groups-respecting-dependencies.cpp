class Solution {
private:
    vector<int> topoSort(const vector<vector<int>>& adj, vector<int>& indegree) {
        int nodes = adj.size();
        queue<int> q;
        for (int i = 0; i < nodes; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        order.reserve(nodes);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (int v : adj[u]) {
                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        return order.size() == nodes ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int total_groups = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = total_groups++;
            }
        }
        vector<vector<int>> item_adj(n);
        vector<int> item_indegree(n, 0);

        vector<vector<int>> group_adj(total_groups);
        vector<int> group_indegree(total_groups, 0);

        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                item_adj[prev].push_back(curr);
                item_indegree[curr]++;

                if (group[prev] != group[curr]) {
                    group_adj[group[prev]].push_back(group[curr]);
                    group_indegree[group[curr]]++;
                }
            }
        }

        vector<int> item_order = topoSort(item_adj, item_indegree);
        vector<int> group_order = topoSort(group_adj, group_indegree);

        if (item_order.empty() || group_order.empty()) {
            return {};
        }

        vector<vector<int>> items_by_group(total_groups);
        for (int item : item_order) {
            items_by_group[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : group_order) {
            for (int item : items_by_group[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<bool> on(101, false);
        for (int b : bulbs) {
            on[b] = !on[b];
        }

        vector<int> ans;
        for (int b = 1; b <= 100; ++b) {
            if (on[b]) ans.push_back(b);
        }
        return ans;
    }
};
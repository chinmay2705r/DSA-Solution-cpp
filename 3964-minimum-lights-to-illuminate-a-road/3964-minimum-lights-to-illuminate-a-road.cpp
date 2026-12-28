
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());

        int* diff = new int[n + 1]();
        for (int i = 0; i < n; ++i) {
            int v = lights[i];
            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);
                diff[l] += 1;
                diff[r + 1] -= 1;
            }
        }

        bool* covered = new bool[n]();
        int cur = 0;
        for (int i = 0; i < n; ++i) {
            cur += diff[i];
            if (cur > 0) {
                covered[i] = true;
            }
        }

        int added = 0;
        int i = 0;
        while (i < n) {
            if (covered[i]) {
                ++i;
                continue;
            }
            int pos = min(n - 1, i + 1);
            ++added;
            i = pos + 2;
        }

        delete[] diff;
        delete[] covered;
        return added;
    }
};
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            int v = lights[i];
            if (v > 0) {
                diff[max(0, i - v)]++;
                diff[min(n - 1, i + v) + 1]--;
            }
        }

        int count = 0;
        int active = 0;
        int coveredUntil = -1;

        for (int i = 0; i < n; i++) {
            active += diff[i];
            if (active == 0 && i > coveredUntil) {
                count++;
                coveredUntil = i + 2;
            }
        }
        return count;
    }
};
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        vector<int> left(n + 1, m), right(n + 1, -1);

        left[0] = -1;
        for (int i = 0, j = 0; i < n; i++, j++) {
            while (j < m && t[j] != s[i])
                j++;
            if (j == m)
                break;
            left[i + 1] = j;
        }

        right[n] = m;
        for (int i = n - 1, j = m - 1; i >= 0; i--, j--) {
            while (j >= 0 && t[j] != s[i])
                j--;
            if (j < 0)
                break;
            right[i] = j;
        }

        for (int i = 0; i < n; i++) {
            if (right[i + 1] - left[i] >= 2)
                return true;
        }
        return false;
    }
};
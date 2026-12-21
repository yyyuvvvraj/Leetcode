
class Solution {
public:
    int n, m;
    string a, b;

    unordered_map<string, bool> memo;

    bool dfs(int i, int j, int diff) {
        string key = to_string(i) + "," +
                     to_string(j) + "," +
                     to_string(diff);

        if (memo.count(key))
            return memo[key];

        if (i == n && j == m)
            return memo[key] = (diff == 0);

        // Parse numbers from s1
        if (i < n && isdigit(a[i])) {
            int num = 0;

            for (int k = i; k < n && k < i + 3 &&
                 isdigit(a[k]); k++) {

                num = num * 10 + (a[k] - '0');

                if (dfs(k + 1, j, diff + num))
                    return memo[key] = true;
            }

            return memo[key] = false;
        }

        // Parse numbers from s2
        if (j < m && isdigit(b[j])) {
            int num = 0;

            for (int k = j; k < m && k < j + 3 &&
                 isdigit(b[k]); k++) {

                num = num * 10 + (b[k] - '0');

                if (dfs(i, k + 1, diff - num))
                    return memo[key] = true;
            }

            return memo[key] = false;
        }

        // s1 has extra wildcard positions
        if (diff > 0) {
            if (j < m && isalpha(b[j])) {
                if (dfs(i, j + 1, diff - 1))
                    return memo[key] = true;
            }
        }

        // s2 has extra wildcard positions
        else if (diff < 0) {
            if (i < n && isalpha(a[i])) {
                if (dfs(i + 1, j, diff + 1))
                    return memo[key] = true;
            }
        }

        // Both sides have literal characters
        else {
            if (i < n && j < m &&
                isalpha(a[i]) &&
                isalpha(b[j]) &&
                a[i] == b[j]) {

                if (dfs(i + 1, j + 1, 0))
                    return memo[key] = true;
            }
        }

        return memo[key] = false;
    }

    bool possiblyEquals(string s1, string s2) {
        a = s1;
        b = s2;

        n = a.size();
        m = b.size();

        memo.clear();

        return dfs(0, 0, 0);
    }
};

//
// Created by Yuvraj Rajni Sachin Deshmukh on 21/12/26.
//

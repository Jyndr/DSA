class Solution {
public:
    void f(int nodei, int nodej, vector<vector<int>>& land,
           vector<vector<int>>& vis, int& r2, int& c2, int n, int m) {
        vis[nodei][nodej] = 1;
        r2 = max(r2, nodei);
        c2 = max(c2, nodej);

        int delr[4] = {-1, 1, 0, 0};
        int delc[4] = {0, 0, -1, 1};

        for (int i = 0; i < 4; i++) {
            int newr = nodei + delr[i];
            int newc = nodej + delc[i];
            if (newr < n && newc < m && newr >= 0 && newc >= 0 &&
                vis[newr][newc] == 0 && land[newr][newc] == 1) {
                f(newr, newc, land, vis, r2, c2, n, m);
            }
        }
        return;
    }
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int n = land.size();
        int m = land[0].size();

        vector<vector<int>> vis(n, vector<int>(m, 0));
        vector<vector<int>> ans;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (land[i][j] == 1 && vis[i][j] == 0) {
                    int r2 = INT_MIN, c2 = INT_MIN;
                    f(i, j, land, vis, r2, c2, n, m);
                    ans.push_back({i, j, r2, c2});
                }
            }
        }

        return ans;
    }
};
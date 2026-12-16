class Solution {
public:
    int f(vector<vector<int>> grid) {
        int n = grid.size();
        int m = grid[0].size();
        int res = 0;

        for (int i = 1; i < n; i++) {
            for (int j = 1; j < m - 1; j++) {
                if (grid[i][j] && grid[i - 1][j]) {
                    grid[i][j] =
                        min(grid[i - 1][j - 1], grid[i - 1][j + 1]) + 1;
                    res += grid[i][j] - 1;
                }
            }
        }

        return res;
    }
    int countPyramids(vector<vector<int>>& grid) {
        int res = f(grid);
        reverse(begin(grid) , end(grid));
        res += f(grid);

        return res;
    }
};
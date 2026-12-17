class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> left(n), right(n);

        left[0] = 1;
        left[1] = 2;
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] += left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }

        right[n - 1] = 1;
        right[n - 2] = 2;
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i] - nums[i + 1] == nums[i + 1] - nums[i + 2]) {
                right[i] += right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        int ans = 0;

        for (int i = 0; i < n; i++) {
            // joining only left
            if (i - 1 >= 0) {
                ans = max(ans, 1 + left[i - 1]);
            }

            // joining only right
            if (i + 1 < n) {
                ans = max(ans, 1 + right[i + 1]);
            }

            //  merging both
            if (i > 0 && i < n - 1 && (nums[i + 1] - nums[i - 1]) % 2 == 0) {
                int d = (nums[i + 1] - nums[i - 1]) / 2;
                int right_len = 1, left_len = 1;
                if (i > 1 && d == nums[i - 1] - nums[i - 2]) {
                    left_len = left[i - 1];
                }
                if (i + 2 < n && d == nums[i + 2] - nums[i + 1]) {
                    right_len = right[i + 1];
                }
                ans = max(ans, 1 + left_len + right_len);
            }
        }

        return ans;
    }
};
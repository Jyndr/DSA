class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        if (n <= 2) {
            return n;
        }

        vector<int> prefix(n), suffix(n);

        for (int i = 0; i < n; i++) {
            if (i > 0 && nums[i] >= nums[i - 1]) {
                prefix[i] = prefix[i - 1] + 1;
            } else {
                prefix[i] = 1;
            }
        }

        for (int i = n - 1; i >= 0; i--) {
            if (i < n - 1 && nums[i] <= nums[i + 1]) {
                suffix[i] = suffix[i + 1] + 1;
            } else {
                suffix[i] = 1;
            }
        }

        int ans = 1;
        for (int i = 0; i < n; i++) {
            if (i == 0) {
                ans = max(ans, suffix[1] + 1);
            } else if (i == n - 1) {
                ans = max(ans, prefix[n - 2] + 1);
            } else {
                // case 1 - extend left
                ans = max(ans, prefix[i - 1] + 1);

                // case 2 - extend right
                ans = max(ans, suffix[i + 1] + 1);

                // case 3 merge them both
                if (nums[i - 1] <= nums[i + 1]) {
                    ans = max(ans, prefix[i - 1] + 1 + suffix[i + 1]);
                }
            }
        }

        return ans;
    }
};
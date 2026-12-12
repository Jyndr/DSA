class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long a = 0, b = 0;
        int taken = -1;
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            if ((abs(nums[i] * 1LL)) > abs(a)) {
                a = nums[i];
                taken = i;
            }
        }

        for (int i = 0; i < n; i++) {
            if ((abs(nums[i] * 1LL)) > abs(b) && taken != i) {
                b = nums[i];
            }
        }
        if (a * b * 1LL < 0LL) {
            return (a * b) * (-1e5 * 1LL);
        } else {
            return a * b * 1e5 * 1LL;
        }
    }
};
class Solution {
public:
    long long f(long long prev_neg, long long prev_pos, long long next_neg,
                long long next_pos) {
        long long ans = LLONG_MIN;
        if (prev_pos >= 0 && next_pos >= 0) {
            ans = max(ans, prev_pos * next_pos * 100000LL);
        }
        if (prev_neg < 0 && next_pos >= 0) {
            ans = max(ans, prev_neg * next_pos * -100000LL);
        }
        if (prev_neg < 0 && next_neg < 0) {
            ans = max(ans, prev_neg * next_neg * 100000LL);
        }
        if (prev_pos >= 0 && next_neg < 0) {
            ans = max(ans, prev_pos * next_neg * -100000LL);
        }
        return ans;
    }

    long long edge(long long largest, long long second_largest,
                   long long smallest, long long second_smallest) {
        long long ans = LLONG_MIN;
        if (second_largest >= 0) {
            ans = max(ans, second_largest * largest * 100000LL);
        }
        if (second_smallest < 0) {
            ans = max(ans, second_smallest * smallest * 100000LL);
        }
        if (smallest < 0 && largest >= 0) {
            ans = max(ans, smallest * largest * -100000LL);
        }
        return ans;
    }

    long long maxProduct(vector<int>& nums) {
        int n = nums.size();
        vector<long long> prefix_pos(n, LLONG_MIN), prefix_neg(n, LLONG_MAX);

        long long pos = LLONG_MIN, neg = LLONG_MAX;
        for (int i = 0; i < n; i++) {
            if (nums[i] >= 0) {
                pos = max(pos, 1LL * nums[i]);
            }
            if (nums[i] < 0) {
                neg = min(neg, 1LL * nums[i]);
            }
            prefix_pos[i] = pos;
            prefix_neg[i] = neg;
        }

        vector<long long> suffix_pos(n, LLONG_MIN), suffix_neg(n, LLONG_MAX);
        pos = LLONG_MIN, neg = LLONG_MAX;

        for (int i = n - 1; i >= 0; i--) {
            if (nums[i] >= 0) {
                pos = max(pos, 1LL * nums[i]);
            }
            if (nums[i] < 0) {
                neg = min(neg, 1LL * nums[i]);
            }
            suffix_pos[i] = pos;
            suffix_neg[i] = neg;
        }

        long long ans = LLONG_MIN;
        for (int i = 1; i < n - 1; i++) {
            ans = max(ans, f(prefix_neg[i - 1], prefix_pos[i - 1],
                             suffix_neg[i + 1], suffix_pos[i + 1]));
        }

        // edge cases for index = 0
        long long prev_largest = LLONG_MIN, prev_second_largest = LLONG_MIN;
        long long prev_smallest = LLONG_MAX, prev_second_smallest = LLONG_MAX;

        for (int i = 0; i < n; i++) {
            if (nums[i] > prev_largest) {
                prev_second_largest = prev_largest;
                prev_largest = nums[i];
            } else if (nums[i] > prev_second_largest) {
                prev_second_largest = nums[i];
            }

            if (nums[i] < prev_smallest) {
                prev_second_smallest = prev_smallest;
                prev_smallest = nums[i];
            } else if (nums[i] < prev_second_smallest)
                prev_second_smallest = nums[i];
        }

        ans = max(ans, edge(prev_largest, prev_second_largest, prev_smallest,
                            prev_second_smallest));

        // edge case of index = n - 1
        long long next_largest = LLONG_MIN, next_second_largest = LLONG_MIN;
        long long next_smallest = LLONG_MAX, next_second_smallest = LLONG_MAX;

        for (int i = n - 1; i >= 0; i--) {
            if (nums[i] > next_largest) {
                next_second_largest = next_largest;
                next_largest = nums[i];
            } else if (nums[i] > next_second_largest) {
                next_second_largest = nums[i];
            }

            if (nums[i] < next_smallest) {
                next_second_smallest = next_smallest;
                next_smallest = nums[i];
            } else if (nums[i] < next_second_smallest) {
                next_second_smallest = nums[i];
            }
        }

        ans = max(ans, edge(next_largest, next_second_largest, next_smallest,
                            next_second_smallest));
        return ans;
    }
};
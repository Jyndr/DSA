class Solution {
public:
    vector<int> arrayChange(vector<int>& nums,
                            vector<vector<int>>& operations) {

        unordered_map<int, int> mpp;
        for (int i = 0; i < nums.size(); i++) {
            mpp[nums[i]] = i;
        }

        for (auto it : operations) {
            int idx = mpp[it[0]];
            mpp.erase(nums[idx]);
            nums[idx] = it[1];
            mpp[nums[idx]] = idx;
        }

        return nums;
    }
};
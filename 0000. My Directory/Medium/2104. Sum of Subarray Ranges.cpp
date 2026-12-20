class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        long long sum = 0;

        for (int i = 0; i < n; i++) {
            int mn = nums[i];
            int mx = nums[i];

            for (int j = i; j < n; j++) {
                mn = min(mn, nums[j]);
                mx = max(mx, nums[j]);

                sum += mx - mn;
            }
        }

        return sum;
    }
};
//
// Created by Yuvraj Rajni Sachin Deshmukh on 20/12/26.
//


class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        int n = nums.size();
        long long x = 100000;

        long long ans = LLONG_MIN;

        // Replace one of the three selected elements with +100000
        ans = max(ans, x * nums[0] * nums[1]);
        ans = max(ans, x * nums[n-1] * nums[n-2]);

        // Replace one of the three selected elements with -100000
        ans = max(ans, -x * nums[0] * nums[n-1]);

        // All three selected elements remain unchanged:
        // replacement happens at an unused index
        if (n >= 4) {
            ans = max(ans, 1LL * nums[0] * nums[1] * nums[n-1]);
            ans = max(ans, 1LL * nums[n-1] * nums[n-2] * nums[n-3]);
        }

        return ans;
    }
};


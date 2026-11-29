#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maxLength(vector<int>& nums) {
        int n = nums.size();
        // Every subarray of length 2 is always valid (a * b == lcm(a, b) * gcd(a, b))
        int max_len = 2; 
        
        int left = 0;
        long long prod = 1;
        
        for (int right = 0; right < n; ++right) {
            // Shrink window from the left until nums[right] is coprime with the entire window
            while (gcd(prod, (long long)nums[right]) > 1) {
                prod /= nums[left];
                left++;
            }
            
            prod *= nums[right];
            max_len = max(max_len, right - left + 1);
        }
        
        return max_len;
    }
};

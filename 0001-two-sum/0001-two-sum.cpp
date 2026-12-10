class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {

        unordered_map<int,int> mp;

        for(int i=0;i<nums.size();i++)
        {
            int current = nums[i];

            int complement = target - current;

            if(mp.find(complement) != mp.end())
            {
                return {mp[complement], i};
            }

            mp[current] = i;
        }

        return {};
    }
};
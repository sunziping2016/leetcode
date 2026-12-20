#include <bits/stdc++.h>
#include <cstddef>
#include <gtest/gtest.h>

using namespace std;

class Solution {
public:
  vector<int> maxSlidingWindow(vector<int> &nums, int _k) {
    auto k = static_cast<size_t>(_k);
    if (k == 1) {
      return std::move(nums);
    }
    vector<int> left_prefix_max(nums.size()), right_prefix_max(nums.size());
    for (size_t i = 0; i < nums.size(); ++i) {
      left_prefix_max[i] = i % k == 0 ? nums[i] : max(left_prefix_max[i - 1], nums[i]);
    }
    for (size_t i = nums.size(); i-- > 0;) {
      right_prefix_max[i] =
          i % k == k - 1 || i == nums.size() - 1 ? nums[i] : max(nums[i], right_prefix_max[i + 1]);
    }
    vector<int> result(nums.size() + 1 - k);
    for (size_t i = 0; i < nums.size() + 1 - k; ++i) {
      result[i] = max(right_prefix_max[i], left_prefix_max[i + k - 1]);
    }
    return result;
  }
};

TEST(SlidingWindowMaximumOffline, Case1) {
  vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
  vector<int> result = {3, 3, 5, 5, 6, 7};
  EXPECT_EQ(result, Solution{}.maxSlidingWindow(nums, 3));
}

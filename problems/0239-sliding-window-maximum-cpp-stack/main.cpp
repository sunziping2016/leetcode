#include <algorithm>
#include <bits/stdc++.h>
#include <gtest/gtest.h>

using namespace std;

class Solution {
  struct Candidate {
    int index;
    int value;
  };

public:
  vector<int> maxSlidingWindow(vector<int> &nums, int k) {
    const int n = static_cast<int>(nums.size());
    vector<int> result(n - k + 1);
    deque<Candidate> candidates;

    for (int right = 0; right < n; ++right) {
      const int left = right - k + 1;
      if (!candidates.empty() && candidates.front().index < left)
        candidates.pop_front();
      while (!candidates.empty() && candidates.back().value <= nums[right])
        candidates.pop_back();
      candidates.push_back({right, nums[right]});
      if (left >= 0)
        result[left] = candidates.front().value;
    }

    return result;
  }
};

TEST(SlidingWindowMaximumStack, Case1) {
  vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
  vector<int> result = {3, 3, 5, 5, 6, 7};
  EXPECT_EQ(result, Solution{}.maxSlidingWindow(nums, 3));
}

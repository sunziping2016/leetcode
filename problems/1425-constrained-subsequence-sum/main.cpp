#include <bits/stdc++.h>
#include <gtest/gtest.h>

using namespace std;

class Solution {
public:
  struct Entry {
    int sum;
    int index;
  };
  int constrainedSubsetSum(vector<int> &nums, int k) {
    auto n = static_cast<int>(nums.size());
    deque<Entry> candidates;
    candidates.push_back(Entry{nums[0], 0});
    auto best = nums[0];
    for (int i = 1; i < n; ++i) {
      if (i - candidates.front().index > k)
        candidates.pop_front();
      auto new_sum = nums[i] + max(0, candidates.front().sum);
      best = max(best, new_sum);
      while (!candidates.empty() && candidates.back().sum < new_sum) {
        candidates.pop_back();
      }
      candidates.push_back(Entry{new_sum, i});
    }
    return best;
  };
};

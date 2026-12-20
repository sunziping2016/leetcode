#include <bits/stdc++.h>
#include <gtest/gtest.h>

using namespace std;

class Solution {
public:
  vector<vector<int>> merge(vector<vector<int>> &intervals) {
    if (intervals.empty())
      return {};
    sort(intervals.begin(), intervals.end(),
         [](const auto &a, const auto &b) { return a[0] < b[0]; });
    auto out = intervals.begin();
    for (auto it = std::next(out); it != intervals.end(); ++it) {
      if (it->front() > out->back())
        (++out)->swap(*it);
      else {
        out->back() = std::max(out->back(), it->back());
      }
    }
    intervals.erase(std::next(out), intervals.end());
    return std::move(intervals);
  }
};

TEST(MergeIntervals, Case1) {
  vector<vector<int>> intervals = {{1, 3}, {2, 6}, {8, 10}, {15, 18}};
  vector<vector<int>> result = {{1, 6}, {8, 10}, {15, 18}};
  ASSERT_EQ(result, Solution{}.merge(intervals));
}

TEST(MergeIntervals, Case2) {
  vector<vector<int>> intervals = {{1, 4}, {5, 6}};
  vector<vector<int>> result = {{1, 4}, {5, 6}};
  ASSERT_EQ(result, Solution{}.merge(intervals));
}

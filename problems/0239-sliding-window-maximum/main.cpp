#include <bits/stdc++.h>
#include <cstddef>
#include <gtest/gtest.h>

using namespace std;

class Solution {
public:
  void heap_up(vector<size_t> &heap, vector<size_t> &heap_indice, int nums[], size_t heap_index,
               size_t num_base) {
    if (heap_index == 0) {
      return;
    }
    size_t parent_index = (heap_index - 1) / 2;
    if (nums[(heap[parent_index] + num_base) % heap.size()] <
        nums[(heap[heap_index] + num_base) % heap.size()]) {
      swap(heap_indice[heap[parent_index]], heap_indice[heap[heap_index]]);
      swap(heap[parent_index], heap[heap_index]);
      heap_up(heap, heap_indice, nums, parent_index, num_base);
    }
  }

  void heap_down(vector<size_t> &heap, vector<size_t> &heap_indice, int nums[], size_t heap_index,
                 size_t num_base) {
    size_t left_index = 2 * heap_index + 1;
    size_t right_index = left_index + 1;
    size_t max_index = heap_index;
    if (left_index < heap.size() && nums[(heap[left_index] + num_base) % heap.size()] >
                                        nums[(heap[max_index] + num_base) % heap.size()]) {
      max_index = left_index;
    }
    if (right_index < heap.size() && nums[(heap[right_index] + num_base) % heap.size()] >
                                         nums[(heap[max_index] + num_base) % heap.size()]) {
      max_index = right_index;
    }
    if (max_index != heap_index) {
      swap(heap_indice[heap[max_index]], heap_indice[heap[heap_index]]);
      swap(heap[max_index], heap[heap_index]);
      heap_down(heap, heap_indice, nums, max_index, num_base);
    }
  }

  vector<int> maxSlidingWindow(vector<int> &nums, int _k) {
    if (nums.empty()) {
      return {};
    }
    auto k = static_cast<size_t>(_k);
    // heap position -> array index % k
    vector<size_t> heap(k);
    // array index % k -> heap position
    vector<size_t> heap_idx(k);
    // invariants:
    // heap_index and heap are the mutually inverse mapping of each other.
    for (size_t i = 0; i < k; ++i) {
      heap[i] = i;
      heap_idx[i] = i;
    }
    for (size_t i = k / 2; i-- > 0;) {
      heap_down(heap, heap_idx, nums.data(), i, 0);
    }
    vector<int> result(nums.size() + 1 - k);
    result[0] = nums[heap[0]];
    for (size_t i = 0; i < nums.size() - k; ++i) {
      auto old_num = nums[i];
      auto new_num = nums[i + k];
      auto num_base = k - 1 - i % k;
      if (new_num > old_num) {
        heap_up(heap, heap_idx, nums.data() + i + 1, heap_idx[i % k], num_base);
      } else if (new_num < old_num) {
        heap_down(heap, heap_idx, nums.data() + i + 1, heap_idx[i % k], num_base);
      }
      result[i + 1] = nums[i + 1 + (heap[0] + num_base) % k];
    }
    return result;
  }
};

TEST(SlidingWindowMaximum, Case1) {
  vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
  vector<int> result = {3, 3, 5, 5, 6, 7};
  EXPECT_EQ(result, Solution{}.maxSlidingWindow(nums, 3));
}

#include <bits/stdc++.h>
#include <gtest/gtest.h>
#include <queue>
#include <vector>

using namespace std;

struct ListNode {
  int val;
  ListNode *next;
  ListNode() : val(0), next(nullptr) {}
  ListNode(int x) : val(x), next(nullptr) {}
  ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
  ListNode *mergeKLists(vector<ListNode *> &lists) {
    if (lists.empty()) {
      return nullptr;
    }
    struct ListLess {
      bool operator()(const ListNode *lhs, const ListNode *rhs) const {
        return rhs != nullptr || (lhs == nullptr && lhs->val > rhs->val);
      }
    };
    priority_queue<ListNode *, vector<ListNode *>, ListLess> entries(ListLess{}, std::move(lists));
    ListNode sentinel{}, *curr = &sentinel;
    while (auto entry = entries.top()) {
      entries.pop();
      curr = curr->next = entry;
      entries.push(entry->next);
    }
    curr->next = nullptr;
    return sentinel.next;
  }
};

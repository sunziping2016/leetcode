import sys
from bisect import bisect_left

input = sys.stdin.readline


def solve():
    n = int(input())
    token2id = dict[str, str]()
    for _ in range(n):
        token, id = input().rstrip("\n").split()
        token2id[token] = id
    sentence = input().rstrip("\n")

    tokens = sorted(token2id)
    begin, end = 0, len(tokens)
    prefix = ""
    for c in sentence:
        prefix_begin = prefix + c
        prefix_end = prefix + chr(ord(c) + 1)
        begin = bisect_left(tokens, prefix_begin, begin, end)
        end = bisect_left(tokens, prefix_end, begin, end)
        if end == begin:
            print(token2id[prefix], end=" ")
            begin, end = 0, len(tokens)
            prefix = c
        else:
            prefix = prefix_begin
    print(token2id[prefix])


if __name__ == "__main__":
    solve()

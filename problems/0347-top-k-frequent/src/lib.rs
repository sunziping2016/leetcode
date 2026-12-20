use std::collections::HashMap;

pub struct Solution;

impl Solution {
    pub fn top_k_frequent(mut nums: Vec<i32>, k: i32) -> Vec<i32> {
        nums.sort();
        let mut count = HashMap::new();
        nums.iter().for_each(|&x| {
            *count.entry(x).or_insert(0i32) += 1;
        });
        let mut count = count.iter().collect::<Vec<_>>();
        count.sort_by_key(|&(_, x)| -x);
        count.iter().take(k as usize).map(|&(x, _)| *x).collect()
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn case1() {
        let nums = vec![1, 1, 1, 2, 2, 3];
        let k = 2;
        assert_eq!(Solution::top_k_frequent(nums, k), vec![1, 2]);
    }
}

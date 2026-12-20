package courseschedule

import (
	"testing"
)

func TestCase1(t *testing.T) {
	if !canFinish(2, [][]int{
		{1, 0},
	}) {
		t.Error("fail")
	}
}

func TestCase2(t *testing.T) {
	if canFinish(2, [][]int{
		{1, 0},
		{0, 1},
	}) {
		t.Error("fail")
	}
}

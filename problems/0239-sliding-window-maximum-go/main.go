package slidingwindowmaximum

/// Heap solution by ChatGPT using Go
import "container/heap"

type entry struct {
	value int
	slot  int
}

type windowHeap struct {
	items []entry
	pos   []int // pos[slot] is the current heap index of that slot.
}

func (h *windowHeap) Len() int           { return len(h.items) }
func (h *windowHeap) Less(i, j int) bool { return h.items[i].value > h.items[j].value }

func (h *windowHeap) Swap(i, j int) {
	h.items[i], h.items[j] = h.items[j], h.items[i]
	h.pos[h.items[i].slot] = i
	h.pos[h.items[j].slot] = j
}

// Required by heap.Interface. This heap always contains k entries.
func (*windowHeap) Push(any) { panic("fixed-size heap") }
func (*windowHeap) Pop() any { panic("fixed-size heap") }

func maxSlidingWindow(nums []int, k int) []int {
	h := &windowHeap{items: make([]entry, k), pos: make([]int, k)}
	for i, value := range nums[:k] {
		h.items[i] = entry{value: value, slot: i}
		h.pos[i] = i
	}
	heap.Init(h)

	result := make([]int, len(nums)-k+1)
	result[0] = h.items[0].value

	for i, value := range nums[k:] {
		// nums[i] leaves and nums[i+k] reuses its slot.
		p := h.pos[i%k]
		h.items[p].value = value
		heap.Fix(h, p)
		result[i+1] = h.items[0].value
	}
	return result
}

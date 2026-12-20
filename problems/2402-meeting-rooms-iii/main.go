package main

import (
	"container/heap"
	"fmt"
	"math"
	"sort"
)

type Event struct {
	time int
	room int
}

type Room struct {
	id        int
	available bool
}

type RoomHeap struct {
	rooms []Room
	// room id -> index in heap
	index []int
}

var _ heap.Interface = RoomHeap{}

func NewRoomHeap(n int) RoomHeap {
	rooms := make([]Room, n)
	index := make([]int, n)
	for i := range n {
		rooms[i] = Room{id: i, available: true}
		index[i] = i
	}
	return RoomHeap{rooms, index}
}
func (r RoomHeap) Len() int { return len(r.rooms) }
func (r RoomHeap) Less(i int, j int) bool {
	a := r.rooms[i]
	b := r.rooms[j]
	if a.available != b.available {
		return a.available
	}
	return a.id < b.id
}
func (r RoomHeap) Pop() any   { panic("unimplemented") }
func (r RoomHeap) Push(x any) { panic("unimplemented") }
func (r RoomHeap) Swap(i int, j int) {
	a, b := r.rooms[i].id, r.rooms[j].id
	r.rooms[i], r.rooms[j] = r.rooms[j], r.rooms[i]
	r.index[a], r.index[b] = r.index[b], r.index[a]
}
func (r *RoomHeap) Release(i int) {
	r.rooms[r.index[i]].available = true
	heap.Fix(r, r.index[i])
}
func (r *RoomHeap) IsAvailable() bool {
	return r.rooms[0].available
}
func (r *RoomHeap) Acquire() int {
	r.rooms[0].available = false
	id := r.rooms[0].id
	heap.Fix(r, 0)
	return id
}

type EventHeap []Event

var _ heap.Interface = (*EventHeap)(nil)

func (e EventHeap) Len() int { return len(e) }
func (e EventHeap) Less(i int, j int) bool {
	a, b := e[i], e[j]
	return a.time < b.time
}
func (e *EventHeap) Pop() any {
	old := (*e)[len(*e)-1]
	*e = (*e)[:len(*e)-1]
	return old
}
func (e *EventHeap) Push(x any) {
	*e = append(*e, x.(Event))
}
func (e EventHeap) Swap(i int, j int) { e[i], e[j] = e[j], e[i] }

func mostBooked(n int, meetings [][]int) int {
	sort.Slice(meetings, func(i, j int) bool {
		return meetings[i][0] < meetings[j][0]
	})

	events := make(EventHeap, 0, len(meetings))
	rooms := NewRoomHeap(n)
	room_counts := make([]int, n)

	for len(meetings) != 0 {
		time := math.MaxInt
		if len(events) != 0 {
			time = min(time, events[0].time)
		}
		if rooms.IsAvailable() {
			time = min(time, meetings[0][0])
		}
		// process complete
		for len(events) != 0 && events[0].time <= time {
			event := heap.Pop(&events).(Event)
			rooms.Release(event.room)
		}
		// process pending meetings
		for len(meetings) != 0 && meetings[0][0] <= time && rooms.IsAvailable() {
			meeting := meetings[0]
			meetings = meetings[1:]
			i := rooms.Acquire()
			room_counts[i] += 1
			heap.Push(&events, Event{
				time: time + (meeting[1] - meeting[0]),
				room: i,
			})
		}
	}

	best := 0
	for i := 1; i < n; i += 1 {
		if room_counts[i] > room_counts[best] {
			best = i
		}
	}
	return best
}

// Well, this is ChatGPT solution after I complain I wrote many code
//
// func mostBooked(n int, meetings [][]int) int {
// 	slices.SortFunc(meetings, slices.Compare[[]int])
//
// 	freeAt := make([]int, n)
// 	counts := make([]int, n)
//
// 	for _, m := range meetings {
// 		start := m[0]
// 		duration := m[1] - m[0]
//
// 		room := 0
// 		for i, t := range freeAt {
// 			if t <= start {
// 				room = i
// 				break
// 			}
// 			if t < freeAt[room] {
// 				room = i
// 			}
// 		}
//
// 		freeAt[room] = max(start, freeAt[room]) + duration
// 		counts[room]++
// 	}
//
// 	return slices.Index(counts, slices.Max(counts))
// }

func main() {
	fmt.Print(mostBooked(3,
		[][]int{
			{1, 20}, {2, 10}, {3, 5}, {4, 9}, {6, 8},
		}))
}

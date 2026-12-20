package courseschedule

type visitState uint8

const (
	unvisited visitState = iota
	visiting
	finished
)

func hasCycle(graph [][]int, state []visitState, u int) bool {
	state[u] = visiting

	for _, v := range graph[u] {
		switch state[v] {
		case visiting:
			return true
		case unvisited:
			if hasCycle(graph, state, v) {
				return true
			}
		}
	}

	state[u] = finished
	return false
}

func canFinish(numCourses int, prerequisites [][]int) bool {
	graph := make([][]int, numCourses)
	for _, pair := range prerequisites {
		a, b := pair[0], pair[1]
		graph[a] = append(graph[a], b)
	}

	// // ChatGPT's memory allocation optimization
	// // or further, using CSR representation
	// degree := make([]int, numCourses)
	// for _, pair := range prerequisites {
	//     degree[pair[0]]++
	// }
	//
	// graph := make([][]int, numCourses)
	// edges := make([]int, len(prerequisites))
	//
	// for i, d := range degree {
	//     graph[i] = edges[:0:d]
	//     edges = edges[d:]
	// }
	//
	// for _, pair := range prerequisites {
	//     a, b := pair[0], pair[1]
	//     graph[a] = append(graph[a], b)
	// }

	state := make([]visitState, numCourses)
	for u := range graph {
		if state[u] == unvisited && hasCycle(graph, state, u) {
			return false
		}
	}
	return true
}

# Knight Game — Graph Search Project

A C implementation of a **Knight's Tour pathfinding problem** on an NxN chessboard, solved using various classical AI search algorithms. The knight moves according to standard chess rules, and the goal is to find a path from a given start position to a target position while avoiding blocked cells.

---

## Files

| File | Description |
|---|---|
| `GRAPH_SEARCH.c` | Main entry point; handles user input and dispatches search algorithms |
| `GRAPH_SEARCH.h` | Header file with all declarations and configuration constants |
| `Standart_Search.c` | Core search algorithm implementations (BFS, DFS, A*, etc.) |
| `HashTable.c / .h` | Hash table used for the explored set (graph search) |
| `SpecificToProblem.c` | Problem-specific logic: state creation, move generation, heuristic, goal test |
| `data_types.h` | Shared data type definitions (State, Node, Queue, etc.) |

---

## Supported Algorithms

| # | Algorithm |
|---|---|
| 1 | Breadth-First Search (BFS) |
| 2 | Uniform-Cost Search |
| 3 | Depth-First Search (DFS) |
| 4 | Depth-Limited Search |
| 5 | Iterative Deepening Search (IDS) |
| 6 | Greedy Best-First Search |
| 7 | A* Search |
| 8 | Generalized A* Search |

---

## Board Configuration

- Board size: **3x3 to 32x32** (entered at runtime)
- Blocked cells are defined in `SpecificToProblem.c` inside `Set_Blocked_Cells()`:
  ```c
  blocked[2][4] = 1; // row 2, col 4
  blocked[5][0] = 1; // row 5, col 0
  blocked[1][1] = 1; // row 1, col 1
  ```
  Modify this function to change which cells are blocked.

- Positions are **0-indexed**: `(0,0)` is top-left, `(N-1, N-1)` is bottom-right.

---

## Heuristic Function

Used by Greedy, A\*, and Generalized A\* searches:

```
h(n) = (|x_current - x_goal| + |y_current - y_goal|) / 3.0
```

Manhattan distance divided by 3, which approximates the minimum number of knight moves needed.

---

## Compilation

### Linux / macOS / WSL
```bash
gcc -o search_program GRAPH_SEARCH.c Standart_Search.c HashTable.c SpecificToProblem.c -lm
```

### Windows (MinGW)
Open the **MinGW terminal**, navigate to the project folder, and run:
```bash
cd "/c/Users/<username>/Desktop/knight game proje"
gcc -o search_program GRAPH_SEARCH.c Standart_Search.c HashTable.c SpecificToProblem.c -lm
```

> **Note:** If you get a `multiple definition of BOARD_SIZE` error, run the following fix first:
> ```bash
> sed -i 's/^int BOARD_SIZE;$/extern int BOARD_SIZE;/' GRAPH_SEARCH.h
> ```

---

## Running

```bash
./search_program
```

The program will prompt you step by step:

1. **Board size** — e.g. `8` for an 8x8 board
2. **Algorithm selection** — enter a number from 1 to 8
3. **Max level** — only for Depth-Limited Search
4. **Alpha value** — only for Generalized A* Search
5. **Start position** — enter `x y` (row and column)
6. **Goal position** — enter `x y` (row and column)

### Example
```
Enter board size: 8
Select a method: 7        ← A* Search
Enter x and y [0-7]: 0 0  ← Start: top-left
Enter x and y [0-7]: 7 7  ← Goal: bottom-right
```

---

## Output

- The solution path is printed as a sequence of positions and actions
- Total computation time is shown in milliseconds
- Blocked cells are displayed before the search begins

---

## Constants (in `GRAPH_SEARCH.h`)

| Constant | Default | Description |
|---|---|---|
| `PREDETERMINED_GOAL_STATE` | `1` | If 1, user enters the goal state manually |
| `ACTIONS_NUMBER` | `8` | Number of possible knight moves |
| `MAX_SEARCHED_NODE` | `100,000,000` | Search terminates if this node count is exceeded |

---

## Notes

- The program uses a **tree search** structure (not graph search), so revisited states are not tracked by default. For large boards, algorithms like DFS may run very long.
- The hash table (`HashTable.c`) is available for explored-set tracking if needed.
- All 8 knight moves are encoded in `dx[]` and `dy[]` arrays in `SpecificToProblem.c`.

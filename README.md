# Priority-Based To-Do List (Min-Heap in C)

A console-based To-Do List application written in **C** that uses a **Binary Min-Heap** priority queue to ensure the most urgent task is always processed first.

## Features
- **Add New Task ($O(\log n)$):** Inserts tasks with a custom priority level (`1` = Most Urgent) using bottom-up heapification (`heapifyUp`).
- **Complete Most Urgent Task ($O(\log n)$):** Extracts and removes the root task with the highest urgency using top-down heapification (`heapifyDown`).
- **Peek Most Urgent Task ($O(1)$):** Displays the highest-priority pending task without removing it.
- **View All Tasks:** Displays all pending tasks sorted strictly by priority using a non-destructive temporary heap copy.
- **File Persistence:** Automatically saves and loads tasks via `tasks_data.txt`.

## How to Compile & Run
```bash
gcc todo_priority_queue.c -o todo
./todo

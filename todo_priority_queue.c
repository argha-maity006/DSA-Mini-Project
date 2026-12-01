#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define MAX_DESC 100
#define FILENAME "tasks_data.txt"

// Structure representing a single Task
typedef struct {
    int id;
    char description[MAX_DESC];
    int priority; // 1 = Highest Urgency, larger numbers = lower urgency
} Task;

// Structure representing the Min-Heap Priority Queue
typedef struct {
    Task heap[MAX_TASKS];
    int size;
    int next_id;
} PriorityQueue;

// Function Prototypes
void initQueue(PriorityQueue *pq);
void swap(Task *a, Task *b);
void heapifyUp(PriorityQueue *pq, int index);
void heapifyDown(PriorityQueue *pq, int index);
void insertTask(PriorityQueue *pq, const char *desc, int priority);
Task extractMostUrgent(PriorityQueue *pq, int *success);
void peekMostUrgent(PriorityQueue *pq);
void displayAllTasks(PriorityQueue *pq);
void saveToFile(PriorityQueue *pq);
void loadFromFile(PriorityQueue *pq);

// Initialize the Priority Queue
void initQueue(PriorityQueue *pq) {
    pq->size = 0;
    pq->next_id = 1;
}

// Swap two Task structures
void swap(Task *a, Task *b) {
    Task temp = *a;
    *a = *b;
    *b = temp;
}

// Maintain Min-Heap property moving upwards (used after insertion)
void heapifyUp(PriorityQueue *pq, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (pq->heap[index].priority < pq->heap[parent].priority) {
            swap(&pq->heap[index], &pq->heap[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

// Maintain Min-Heap property moving downwards (used after extraction)
void heapifyDown(PriorityQueue *pq, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < pq->size && pq->heap[left].priority < pq->heap[smallest].priority) {
        smallest = left;
    }
    if (right < pq->size && pq->heap[right].priority < pq->heap[smallest].priority) {
        smallest = right;
    }

    if (smallest != index) {
        swap(&pq->heap[index], &pq->heap[smallest]);
        heapifyDown(pq, smallest);
    }
}

// Insert a new task into the Priority Queue - O(log n)
void insertTask(PriorityQueue *pq, const char *desc, int priority) {
    Task newTask;

    if (pq->size >= MAX_TASKS) {
        printf("\n[Error] Task list is full! Cannot add more tasks.\n");
        return;
    }

    newTask.id = pq->next_id++;
    strncpy(newTask.description, desc, MAX_DESC - 1);
    newTask.description[MAX_DESC - 1] = '\0';
    newTask.priority = priority;

    pq->heap[pq->size] = newTask;
    heapifyUp(pq, pq->size);
    pq->size++;

    printf("\n[Success] Task added (ID: %d | Priority: %d)\n", newTask.id, newTask.priority);
}

// Remove and return the most urgent task (Root of Min-Heap) - O(log n)
Task extractMostUrgent(PriorityQueue *pq, int *success) {
    Task emptyTask = {0, "", -1};
    Task root;

    if (pq->size <= 0) {
        *success = 0;
        return emptyTask;
    }

    root = pq->heap[0];
    pq->heap[0] = pq->heap[pq->size - 1];
    pq->size--;
    heapifyDown(pq, 0);

    *success = 1;
    return root;
}

// View the most urgent task without removing it - O(1)
void peekMostUrgent(PriorityQueue *pq) {
    if (pq->size <= 0) {
        printf("\n[Info] No pending tasks in the queue.\n");
        return;
    }
    printf("\n>>> MOST URGENT TASK <<<\n");
    printf("ID: %d | Priority: %d | Task: %s\n",
           pq->heap[0].id, pq->heap[0].priority, pq->heap[0].description);
}

// Display tasks in strict priority order (using a temporary copy of the heap)
void displayAllTasks(PriorityQueue *pq) {
    PriorityQueue tempPQ;
    int success;
    Task t;

    if (pq->size <= 0) {
        printf("\n[Info] Your To-Do list is currently empty.\n");
        return;
    }

    tempPQ = *pq;

    printf("\n============================================================\n");
    printf("              PENDING TASKS (BY URGENCY ORDER)              \n");
    printf("============================================================\n");
    printf("%-6s | %-10s | %s\n", "ID", "Priority", "Task Description");
    printf("------------------------------------------------------------\n");

    while (tempPQ.size > 0) {
        t = extractMostUrgent(&tempPQ, &success);
        printf("%-6d | %-10d | %s\n", t.id, t.priority, t.description);
    }
    printf("============================================================\n");
}

// Save tasks to file so data persists after closing the program
void saveToFile(PriorityQueue *pq) {
    int i;
    FILE *fp = fopen(FILENAME, "w");
    if (!fp) {
        printf("\n[Error] Could not save tasks to file.\n");
        return;
    }

    fprintf(fp, "%d %d\n", pq->size, pq->next_id);
    for (i = 0; i < pq->size; i++) {
        fprintf(fp, "%d|%d|%s\n", pq->heap[i].id, pq->heap[i].priority, pq->heap[i].description);
    }
    fclose(fp);
    printf("\n[Saved] All tasks saved to '%s'.\n", FILENAME);
}

// Load saved tasks on startup
void loadFromFile(PriorityQueue *pq) {
    int i;
    FILE *fp = fopen(FILENAME, "r");
    if (!fp) return; // No saved file yet

    if (fscanf(fp, "%d %d\n", &pq->size, &pq->next_id) != 2) {
        fclose(fp);
        return;
    }

    for (i = 0; i < pq->size; i++) {
        fscanf(fp, "%d|%d|%[^\n]\n", &pq->heap[i].id, &pq->heap[i].priority, pq->heap[i].description);
    }
    fclose(fp);
}

int main() {
    PriorityQueue pq;
    int choice, priority, success;
    char description[MAX_DESC];

    initQueue(&pq);
    loadFromFile(&pq);

    while (1) {
        printf("\n--- PRIORITY TO-DO LIST (MIN-HEAP) ---\n");
        printf("1. Add New Task\n");
        printf("2. Complete Most Urgent Task (Pop/Extract)\n");
        printf("3. View Most Urgent Task (Peek)\n");
        printf("4. View All Tasks (Sorted by Priority)\n");
        printf("5. Save & Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // Clear invalid input buffer
            printf("\n[Error] Please enter a valid number.\n");
            continue;
        }
        getchar(); // Consume trailing newline

        switch (choice) {
            case 1:
                printf("Enter task description: ");
                fgets(description, MAX_DESC, stdin);
                description[strcspn(description, "\n")] = '\0'; // Remove newline

                printf("Enter priority (1 = Most Urgent, 2 = High, 3 = Medium, 4 = Low): ");
                scanf("%d", &priority);
                if (priority < 1) priority = 1;

                insertTask(&pq, description, priority);
                break;

            case 2: {
                Task urgent = extractMostUrgent(&pq, &success);
                if (success) {
                    printf("\n[Completed & Removed] ID: %d | Priority: %d | Task: \"%s\"\n",
                           urgent.id, urgent.priority, urgent.description);
                } else {
                    printf("\n[Info] No tasks to complete! Queue is empty.\n");
                }
                break;
            }

            case 3:
                peekMostUrgent(&pq);
                break;

            case 4:
                displayAllTasks(&pq);
                break;

            case 5:
                saveToFile(&pq);
                printf("Exiting program. Goodbye!\n");
                return 0;

            default:
                printf("\n[Error] Invalid choice. Select 1-5.\n");
        }
    }

    return 0;
}

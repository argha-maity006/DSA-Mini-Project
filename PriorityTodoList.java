import java.util.ArrayList;
import java.util.Scanner;

class Task {
    int id;
    String title;
    int priority; // Lower number = higher urgency (1 = Most Urgent)

    public Task(int id, String title, int priority) {
        this.id = id;
        this.title = title;
        this.priority = priority;
    }
}

class MinHeapPriorityQueue {
    private ArrayList<Task> heap;
    private int nextId;

    public MinHeapPriorityQueue() {
        this.heap = new ArrayList<>();
        this.nextId = 1;
    }

    // Copy constructor for non-destructive sorted display
    public MinHeapPriorityQueue(MinHeapPriorityQueue other) {
        this.heap = new ArrayList<>(other.heap);
        this.nextId = other.nextId;
    }

    private void swap(int i, int j) {
        Task temp = heap.get(i);
        heap.set(i, heap.get(j));
        heap.set(j, temp);
    }

    // Restore Min-Heap property upwards after insertion - O(log n)
    private void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (heap.get(index).priority < heap.get(parent).priority) {
                swap(index, parent);
                index = parent;
            } else {
                break;
            }
        }
    }

    // Restore Min-Heap property downwards after extraction - O(log n)
    private void heapifyDown(int index) {
        int size = heap.size();
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            if (left < size && heap.get(left).priority < heap.get(smallest).priority) {
                smallest = left;
            }
            if (right < size && heap.get(right).priority < heap.get(smallest).priority) {
                smallest = right;
            }
            if (smallest != index) {
                swap(index, smallest);
                index = smallest;
            } else {
                break;
            }
        }
    }

    // Add a new task - O(log n)
    public void addTask(String title, int priority) {
        Task newTask = new Task(nextId++, title, priority);
        heap.add(newTask);
        heapifyUp(heap.size() - 1);
        System.out.println("\n[+] Task added: \"" + newTask.title + "\" (Priority: " + newTask.priority + ")");
    }

    // View the most urgent task without removing it - O(1)
    public void peekTask() {
        if (heap.isEmpty()) {
            System.out.println("\n[!] No pending tasks.");
            return;
        }
        Task top = heap.get(0);
        System.out.println("\n[*] Most Urgent Task -> [ID: " + top.id + "] \"" + top.title + "\" (Priority: " + top.priority + ")");
    }

    // Remove and return the most urgent task - O(log n)
    public Task extractMin() {
        if (heap.isEmpty()) {
            return null;
        }
        Task urgent = heap.get(0);
        Task last = heap.remove(heap.size() - 1);
        if (!heap.isEmpty()) {
            heap.set(0, last);
            heapifyDown(0);
        }
        return urgent;
    }

    public void completeTask() {
        Task urgent = extractMin();
        if (urgent == null) {
            System.out.println("\n[!] No tasks to complete.");
            return;
        }
        System.out.println("\n[✓] Completed Most Urgent Task -> [ID: " + urgent.id + "] \"" + urgent.title + "\" (Priority: " + urgent.priority + ")");
    }

    // Display all tasks sorted by urgency - O(n log n)
    public void displayAllTasks() {
        if (heap.isEmpty()) {
            System.out.println("\n[!] Your To-Do list is empty.");
            return;
        }

        MinHeapPriorityQueue temp = new MinHeapPriorityQueue(this);
        System.out.println("\n--- Pending Tasks (Most Urgent First) ---");
        System.out.printf("%-5s %-10s %s%n", "ID", "Priority", "Task Title");
        System.out.println("-----------------------------------------");

        while (!temp.heap.isEmpty()) {
            Task top = temp.extractMin();
            System.out.printf("%-5d %-10d %s%n", top.id, top.priority, top.title);
        }
        System.out.println("-----------------------------------------");
    }
}

public class PriorityTodoList {
    public static void main(String[] args) {
        MinHeapPriorityQueue pq = new MinHeapPriorityQueue();
        Scanner scanner = new Scanner(System.in);

        while (true) {
            System.out.println("\n=== PRIORITY TO-DO LIST (MIN-HEAP) ===");
            System.out.println("1. Add Task");
            System.out.println("2. View Most Urgent Task (Peek)");
            System.out.println("3. Complete Most Urgent Task (Extract-Min)");
            System.out.println("4. View All Tasks (Sorted by Urgency)");
            System.out.println("5. Exit");
            System.out.print("Enter your choice: ");

            if (!scanner.hasNextInt()) {
                System.out.println("\n[!] Invalid input. Please enter a number 1-5.");
                scanner.next();
                continue;
            }

            int choice = scanner.nextInt();
            scanner.nextLine(); // Consume newline

            switch (choice) {
                case 1:
                    System.out.print("Enter task title: ");
                    String title = scanner.nextLine();

                    System.out.print("Enter priority (1 = Highest Urgency, higher number = Lower Urgency): ");
                    while (!scanner.hasNextInt()) {
                        System.out.print("Please enter a valid integer priority: ");
                        scanner.next();
                    }
                    int priority = scanner.nextInt();
                    if (priority < 1) priority = 1;

                    pq.addTask(title, priority);
                    break;

                case 2:
                    pq.peekTask();
                    break;

                case 3:
                    pq.completeTask();
                    break;

                case 4:
                    pq.displayAllTasks();
                    break;

                case 5:
                    System.out.println("\nExiting To-Do List. Goodbye!");
                    scanner.close();
                    return;

                default:
                    System.out.println("\n[!] Invalid choice. Please select 1-5.");
            }
        }
    }
}
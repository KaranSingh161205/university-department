#include <stdio.h>
#include <string.h>

#define MAX 20

int adj[MAX][MAX];       // adjacency matrix
char dept[MAX][30];      // stores department names
int visited[MAX];        // keeps track of visited nodes
int n = 0;               // total number of departments

// variables for BFS queue
int queue[MAX];
int front = -1, rear = -1;

// function to add element in queue
void enqueue(int v) {
    if (rear == MAX - 1) {
        return;
    }
    if (front == -1) {
        front = 0;
    }
    rear++;
    queue[rear] = v;
}

// function to remove element from queue
int dequeue() {
    if (front == -1 || front > rear) {
        return -1;
    }
    int temp = queue[front];
    front++;
    return temp;
}

// add a new department
void addDepartment(char name[]) {
    if (n >= MAX) {
        printf("Cannot add more departments.\n");
        return;
    }
    strcpy(dept[n], name);
    n++;
}

// connect two departments
void addConnection(int u, int v) {
    if (u >= n || v >= n || u < 0 || v < 0) {
        printf("Invalid department number!\n");
        return;
    }
    adj[u][v] = 1;
    adj[v][u] = 1; // because path goes both ways
}

// print all departments with their index number
void showDepartments() {
    printf("\nList of Departments:\n");
    for (int i = 0; i < n; i++) {
        printf("%d - %s\n", i, dept[i]);
    }
}

// print the 2D adjacency matrix
void showMatrix() {
    printf("\nAdjacency Matrix:\n\t");
    for (int i = 0; i < n; i++) {
        printf("%d\t", i);
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%d\t", i);
        for (int j = 0; j < n; j++) {
            printf("%d\t", adj[i][j]);
        }
        printf("(%s)\n", dept[i]);
    }
}

// Breadth First Search
void bfs(int start) {
    // reset visited array and queue
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }
    front = -1;
    rear = -1;

    visited[start] = 1;
    enqueue(start);

    printf("\nBFS Traversal: ");
    while (front != -1 && front <= rear) {
        int current = dequeue();
        printf("%s -> ", dept[current]);

        for (int i = 0; i < n; i++) {
            if (adj[current][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                enqueue(i);
            }
        }
    }
    printf("END\n");
}

// Depth First Search (recursive)
void dfs(int v) {
    visited[v] = 1;
    printf("%s -> ", dept[v]);

    for (int i = 0; i < n; i++) {
        if (adj[v][i] == 1 && visited[i] == 0) {
            dfs(i);
        }
    }
}

// check if two departments are connected directly or indirectly
void checkPath(int start, int end) {
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }
    front = -1;
    rear = -1;

    visited[start] = 1;
    enqueue(start);

    int found = 0;
    while (front != -1 && front <= rear) {
        int current = dequeue();
        if (current == end) {
            found = 1;
            break;
        }
        for (int i = 0; i < n; i++) {
            if (adj[current][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                enqueue(i);
            }
        }
    }

    if (found == 1) {
        printf("\nYes, there is a path between %s and %s.\n", dept[start], dept[end]);
    } else {
        printf("\nNo, there is no path between %s and %s.\n", dept[start], dept[end]);
    }
}

int main() {
    int choice, u, v, start;
    char name[30];

    // adding some default departments so we can test easily
    addDepartment("Admin_Block");   // 0
    addDepartment("CSE_Dept");      // 1
    addDepartment("IT_Dept");       // 2
    addDepartment("ECE_Dept");      // 3
    addDepartment("Library");       // 4

    // default connections
    addConnection(0, 1);
    addConnection(0, 4);
    addConnection(1, 2);
    addConnection(1, 3);
    addConnection(2, 4);

    while (1) {
        printf("\n--- University Department Connection System ---\n");
        printf("1. Show Departments\n");
        printf("2. Add Department\n");
        printf("3. Connect Two Departments\n");
        printf("4. Show Adjacency Matrix\n");
        printf("5. BFS Traversal\n");
        printf("6. DFS Traversal\n");
        printf("7. Check Connection Between Two Departments\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            showDepartments();
        }
        else if (choice == 2) {
            printf("Enter department name (use _ instead of space): ");
            scanf("%s", name);
            addDepartment(name);
            printf("Department added!\n");
        }
        else if (choice == 3) {
            showDepartments();
            printf("Enter first department number: ");
            scanf("%d", &u);
            printf("Enter second department number: ");
            scanf("%d", &v);
            addConnection(u, v);
            printf("Connected!\n");
        }
        else if (choice == 4) {
            showMatrix();
        }
        else if (choice == 5) {
            showDepartments();
            printf("Enter starting department number: ");
            scanf("%d", &start);
            if (start >= 0 && start < n) {
                bfs(start);
            } else {
                printf("Invalid department number!\n");
            }
        }
        else if (choice == 6) {
            showDepartments();
            printf("Enter starting department number: ");
            scanf("%d", &start);
            if (start >= 0 && start < n) {
                // reset visited before DFS
                for (int i = 0; i < n; i++) {
                    visited[i] = 0;
                }
                printf("\nDFS Traversal: ");
                dfs(start);
                printf("END\n");
            } else {
                printf("Invalid department number!\n");
            }
        }
        else if (choice == 7) {
            showDepartments();
            printf("Enter first department number: ");
            scanf("%d", &u);
            printf("Enter second department number: ");
            scanf("%d", &v);
            if (u >= 0 && u < n && v >= 0 && v < n) {
                checkPath(u, v);
            } else {
                printf("Invalid department numbers!\n");
            }
        }
        else if (choice == 8) {
            printf("Exiting program...\n");
            break;
        }
        else {
            printf("Wrong choice, please try again.\n");
        }
    }

    return 0;
}
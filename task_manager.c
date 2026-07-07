#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DESC 100
#define FILE_NAME "tasks.bin"

typedef struct {
    int id;
    char description[MAX_DESC];
    int is_completed;
} Task;

// Function Prototypes
void addTask();
void listTasks();
void completeTask();
void clearInputBuffer();

int main() {
    int choice;
    while (1) {
        printf("\n--- SYSTEM TASK MANAGER ---\n");
        printf("1. Add New Task\n");
        printf("2. List All Tasks\n");
        printf("3. Mark Task as Complete\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Numeric choices only.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: addTask(); break;
            case 2: listTasks(); break;
            case 3: completeTask(); break;
            case 4: printf("Exiting application.\n"); exit(0);
            default: printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void addTask() {
    FILE *file = fopen(FILE_NAME, "ab+");
    if (!file) {
        perror("Error opening database file");
        return;
    }

    Task newTask;
    // Auto-calculate incremental ID
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    newTask.id = (size / sizeof(Task)) + 1;

    printf("Enter task description: ");
    if (fgets(newTask.description, MAX_DESC, stdin) != NULL) {
        newTask.description[strcspn(newTask.description, "\n")] = '\0'; // Strip newline
    }
    newTask.is_completed = 0;

    fwrite(&newTask, sizeof(Task), 1, file);
    fclose(file);
    printf("Task #%d added successfully!\n", newTask.id);
}

void listTasks() {
    FILE *file = fopen(FILE_NAME, "rb");
    if (!file) {
        printf("No tasks found. Database is clean.\n");
        return;
    }

    Task task;
    printf("\n%-5s %-30s %-10s\n", "ID", "Description", "Status");
    printf("---------------------------------------------\n");
    while (fread(&task, sizeof(Task), 1, file) == 1) {
        printf("%-5d %-30s %-10s\n", 
               task.id, 
               task.description, 
               task.is_completed ? "[✔] Done" : "[ ] Pending");
    }
    fclose(file);
}

void completeTask() {
    FILE *file = fopen(FILE_NAME, "r+b");
    if (!file) {
        printf("No tasks available to update.\n");
        return;
    }

    int targetId;
    printf("Enter Task ID to mark complete: ");
    if (scanf("%d", &targetId) != 1) {
        printf("Invalid ID format.\n");
        clearInputBuffer();
        fclose(file);
        return;
    }

    Task task;
    int found = 0;
    while (fread(&task, sizeof(Task), 1, file) == 1) {
        if (task.id == targetId) {
            task.is_completed = 1;
            // Rollback stream pointer to rewrite the modified struct
            fseek(file, -((long)sizeof(Task)), SEEK_CUR);
            fwrite(&task, sizeof(Task), 1, file);
            found = 1;
            break;
        }
    }

    fclose(file);
    if (found) {
        printf("Task #%d marked as complete.\n", targetId);
    } else {
        printf("Task ID %d not found.\n", targetId);
    }
}
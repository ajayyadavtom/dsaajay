#include <stdio.h>

#define MAX 5

int queue[MAX];
int front = -1, rear = -1;

void addJob() {
    int job;
    if (rear == MAX - 1) {
        printf("Queue Overflow! Printer Queue is full.\n");
        return;
    }
    printf("Enter Job ID to add: ");
    scanf("%d", &job);
    if (front == -1) front = 0;
    rear++;
    queue[rear] = job;
    printf("Job %d added to Printer Queue.\n", job);
}

void processJob() {
    if (front == -1 || front > rear) {
        printf("Queue Underflow! No print jobs to process.\n");
        return;
    }
    printf("Processing Job %d from Printer Queue.\n", queue[front]);
    front++;
}

void displayCount() {
    if (front == -1 || front > rear)
        printf("No print jobs waiting. Queue is empty.\n");
    else
        printf("Number of print jobs waiting: %d\n", rear - front + 1);
}

int main() {

    int choice;

    do {
        printf("\n----- PRINTER QUEUE MENU -----\n");
        printf("1. Add Print Job\n");
        printf("2. Process Print Job\n");
        printf("3. Display Waiting Jobs Count\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addJob(); break;
            case 2: processJob(); break;
            case 3: displayCount(); break;
            case 4: printf("Exiting program.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}

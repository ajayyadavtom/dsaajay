#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char usn[15];
    char name[30];
    int sem;
    char dept[20];
    struct Student *next;
};

struct Student *head = NULL;

// Read details from user into a newly allocated node
struct Student* readStudent() {
    struct Student *s = (struct Student *) malloc(sizeof(struct Student));
    printf("Enter USN: ");
    scanf("%s", s->usn);
    printf("Enter Name: ");
    scanf("%s", s->name);
    printf("Enter Semester (1-8): ");
    scanf("%d", &s->sem);
    printf("Enter Department: ");
    scanf("%s", s->dept);
    s->next = NULL;
    return s;
}

// a. Insert a new student record at the end of the list
void insertEnd() {
    struct Student *s = readStudent();

    if (head == NULL) {
        head = s;
        return;
    }
    struct Student *temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = s;
    printf("Student record added.\n");
}

// b. View all student records
void display() {
    if (head == NULL) {
        printf("No student records.\n");
        return;
    }
    struct Student *temp = head;
    printf("\n%-12s%-15s%-6s%-15s\n", "USN", "Name", "Sem", "Department");
    while (temp != NULL) {
        printf("%-12s%-15s%-6d%-15s\n", temp->usn, temp->name, temp->sem,
temp->dept);
        temp = temp->next;
    }
}

// c. Display student records for a given semester
void displayBySem() {
    int sem;
    printf("Enter semester to search: ");
    scanf("%d", &sem);
    struct Student *temp = head;
    int found = 0;
    printf("\n%-12s%-15s%-6s%-15s\n", "USN", "Name", "Sem", "Department");
    while (temp != NULL) {
        if (temp->sem == sem) {
            printf("%-12s%-15s%-6d%-15s\n", temp->usn, temp->name, temp->sem,
temp->dept);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found) printf("No records found for semester %d.\n", sem);
}

// d. Insert a new student after the student with the given name
void insertAfterName() {
    char name[30];
    printf("Enter name after which new student is to be inserted: ");
    scanf("%s", name);
    struct Student *temp = head;
    while (temp != NULL && strcmp(temp->name, name) != 0)
        temp = temp->next;
    if (temp == NULL) {
        printf("Student with name %s not found.\n", name);
        return;
    }
    struct Student *s = readStudent();

    s->next = temp->next;
    temp->next = s;
    printf("New student inserted after %s.\n", name);
}

// e. Delete a student record based on USN or Name
void deleteRecord() {
    char key[30];
    printf("Enter USN or Name of student to delete: ");
    scanf("%s", key);

    struct Student *temp = head, *prev = NULL;
    while (temp != NULL && strcmp(temp->usn, key) != 0 && strcmp(temp->name,
key) != 0) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Student not found.\n");
        return;
    }
    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;
    free(temp);
    printf("Student record deleted.\n");
}

int main() {
    int choice;
    do {
        printf("\n----- STUDENT RECORD MENU -----\n");
        printf("1. Add Student Record\n");
        printf("2. View All Student Records\n");
        printf("3. Display Records by Semester\n");
        printf("4. Insert Student After a Given Name\n");
        printf("5. Delete Student Record (by USN or Name)\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: insertEnd(); break;
            case 2: display(); break;
            case 3: displayBySem(); break;
            case 4: insertAfterName(); break;
            case 5: deleteRecord(); break;
            case 6: printf("Exiting program.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 6);

    return 0;
}

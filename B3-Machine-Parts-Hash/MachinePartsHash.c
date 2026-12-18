#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10

struct Part {
    char partNum[15];
    char partName[20];
    char modelNum[15];
    char desc[50];
    struct Part *next;
};

struct Part *table[TABLE_SIZE];

// Simple hash function based on Part Number (sum of ASCII values mod table size)
int hashFunc(char *key) {
    int sum = 0;
    for (int i = 0; key[i] != '\0'; i++)
        sum += key[i];
    return sum % TABLE_SIZE;
}


// a. Add a new part (inserted at the head of its bucket - O(1) average)
void addPart() {
    struct Part *p = (struct Part *) malloc(sizeof(struct Part));
    printf("Enter Part Number: ");
    scanf("%s", p->partNum);
    printf("Enter Part Name: ");
    scanf("%s", p->partName);
    printf("Enter Model Number: ");
    scanf("%s", p->modelNum);
    printf("Enter Description: ");
    scanf(" %[^\n]", p->desc);

    int idx = hashFunc(p->partNum);
    p->next = table[idx];
    table[idx] = p;
    printf("Part added successfully.\n");
}

// Print one part's details
void printPart(struct Part *p) {
    printf("Part Number : %s\n", p->partNum);
    printf("Part Name   : %s\n", p->partName);
    printf("Model Number: %s\n", p->modelNum);
    printf("Description : %s\n", p->desc);
}

// c. Search by Part Number - O(1) average, direct hash lookup
struct Part* searchByPartNum(char *key) {
    int idx = hashFunc(key);
    struct Part *p = table[idx];
    while (p != NULL) {
        if (strcmp(p->partNum, key) == 0) return p;
        p = p->next;
    }
    return NULL;
}

// Search by Model Number - no direct hash key, so all buckets are scanned - O(n)
struct Part* searchByModelNum(char *key) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        struct Part *p = table[i];
        while (p != NULL) {
            if (strcmp(p->modelNum, key) == 0) return p;
            p = p->next;
        }
    }
    return NULL;
}

void searchPart() {
    int ch;
    char key[15];
    printf("Search by: 1.Part Number  2.Model Number\nEnter choice: ");
    scanf("%d", &ch);
    printf("Enter value to search: ");
    scanf("%s", key);


    struct Part *p = (ch == 1) ? searchByPartNum(key) :
searchByModelNum(key);
    if (p == NULL)
        printf("Part not found.\n");
    else {
        printf("Part Found:\n");
        printPart(p);
    }
}

// b. Remove a part by Part Number (direct bucket - O(1) average) or Model Number (scan all buckets - O(n))
void removePart() {
    int ch;
    char key[15];
    printf("Remove by: 1.Part Number  2.Model Number\nEnter choice: ");
    scanf("%d", &ch);
    printf("Enter value to remove: ");
    scanf("%s", key);

    int start = (ch == 1) ? hashFunc(key) : 0;
    int end   = (ch == 1) ? hashFunc(key) : TABLE_SIZE - 1;

    for (int i = start; i <= end; i++) {
        struct Part *p = table[i], *prev = NULL;
        while (p != NULL) {
            int match = (ch == 1) ? strcmp(p->partNum, key) == 0
                                   : strcmp(p->modelNum, key) == 0;
            if (match) {
                if (prev == NULL) table[i] = p->next;
                else prev->next = p->next;
                free(p);
                printf("Part removed successfully.\n");
                return;
            }
            prev = p;
            p = p->next;
        }
    }
    printf("Part not found.\n");
}

int main() {
    for (int i = 0; i < TABLE_SIZE; i++) table[i] = NULL;

    int choice;
    do {
        printf("\n----- MACHINE PARTS REPOSITORY MENU -----\n");
        printf("1. Add New Part\n");
        printf("2. Remove a Part (by Part Number / Model Number)\n");
        printf("3. Search Part (by Part Number / Model Number)\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addPart(); break;
            case 2: removePart(); break;

            case 3: searchPart(); break;
            case 4: printf("Exiting program.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}

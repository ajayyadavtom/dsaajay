#include <stdio.h>
#include <string.h>

#define MAX 100

struct Employee {
    int empno;
    char name[30];
    char designation[20];
    char department[20];
    int valid; // 1 = active record, 0 = deleted
};

struct Employee records[MAX]; // actual data (data file)
int recCount = 0;

struct Index {
    int empno; // key
    int pos;   // position of the record in records[]
};

struct Index index_[MAX]; // index table, always kept sorted by empno
int indexCount = 0;

// Binary search on the sorted index table - returns index position, or -1 if not found
int binarySearch(int empno) {
    int lo = 0, hi = indexCount - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (index_[mid].empno == empno) return mid;
        if (index_[mid].empno < empno) lo = mid + 1;

        else hi = mid - 1;
    }
    return -1;
}

// Add a new employee: store record, then insert its key into the sorted index (shifting entries)
void addEmployee() {
    struct Employee e;
    printf("Enter Emp No: ");
    scanf("%d", &e.empno);
    printf("Enter Name: ");
    scanf("%s", e.name);
    printf("Enter Designation: ");
    scanf("%s", e.designation);
    printf("Enter Department: ");
    scanf("%s", e.department);
    e.valid = 1;

    records[recCount] = e;

    int i = indexCount - 1;
    while (i >= 0 && index_[i].empno > e.empno) {
        index_[i + 1] = index_[i];
        i--;
    }
    index_[i + 1].empno = e.empno;
    index_[i + 1].pos = recCount;

    recCount++;
    indexCount++;
    printf("Employee added.\n");
}

// Search employee by emp-no using the index (binary search - O(log n))
void searchEmployee() {
    int empno;
    printf("Enter Emp No to search: ");
    scanf("%d", &empno);
    int idx = binarySearch(empno);
    if (idx == -1) {
        printf("Employee not found.\n");
        return;
    }
    struct Employee e = records[index_[idx].pos];
    printf("Emp No     : %d\n", e.empno);
    printf("Name       : %s\n", e.name);
    printf("Designation: %s\n", e.designation);
    printf("Department : %s\n", e.department);
}

// Remove employee by emp-no: mark record invalid, remove its entry from the index
void removeEmployee() {
    int empno;
    printf("Enter Emp No to remove: ");
    scanf("%d", &empno);
    int idx = binarySearch(empno);

    if (idx == -1) {
        printf("Employee not found.\n");
        return;
    }
    records[index_[idx].pos].valid = 0;
    for (int i = idx; i < indexCount - 1; i++)
        index_[i] = index_[i + 1];
    indexCount--;
    printf("Employee removed.\n");
}

// Display all active employees belonging to a given department
void displayByDept() {
    char dept[20];
    printf("Enter Department to display: ");
    scanf("%s", dept);
    int found = 0;
    printf("\n%-8s%-15s%-15s%-15s\n", "EmpNo", "Name", "Designation",
"Department");
    for (int i = 0; i < recCount; i++) {
        if (records[i].valid && strcmp(records[i].department, dept) == 0) {
            printf("%-8d%-15s%-15s%-15s\n", records[i].empno,
records[i].name,
                   records[i].designation, records[i].department);
            found = 1;
        }
    }
    if (!found) printf("No employees found in department %s.\n", dept);
}

int main() {
    int choice;
    do {
        printf("\n----- EMPLOYEE RECORD MENU -----\n");
        printf("1. Add Employee\n");
        printf("2. Search Employee by Emp No\n");
        printf("3. Remove Employee by Emp No\n");
        printf("4. Display Employees by Department\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: searchEmployee(); break;
            case 3: removeEmployee(); break;
            case 4: displayByDept(); break;
            case 5: printf("Exiting program.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}

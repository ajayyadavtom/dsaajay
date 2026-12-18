#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int coeff, pow;
    struct Node *next;
} Node;

// Create header node (circular list points to itself initially)
Node* createHeader() {
    Node *h = (Node *) malloc(sizeof(Node));
    h->coeff = 0;
    h->pow = -1;
    h->next = h;
    return h;
}

// Insert a term at the end of the circular list (before header)
void insertEnd(Node *header, int c, int p) {
    Node *temp = (Node *) malloc(sizeof(Node));
    temp->coeff = c;
    temp->pow = p;
    Node *ptr = header;
    while (ptr->next != header)
        ptr = ptr->next;
    temp->next = header;
    ptr->next = temp;
}

// Read a polynomial: degree, number of terms, then each (coeff, power)
// Terms must be entered in decreasing order of power
void readPoly(Node *header) {
    int degree, terms, c, p;
    printf("Enter degree of polynomial: ");
    scanf("%d", &degree);
    printf("Enter number of terms: ");
    scanf("%d", &terms);
    printf("Enter terms in decreasing order of power (coefficient power):\n");
    for (int i = 0; i < terms; i++) {

        scanf("%d %d", &c, &p);
        insertEnd(header, c, p);
    }
}

// Display polynomial as cx^p + cx^p + ...
void display(Node *header) {
    Node *p = header->next;
    if (p == header) {
        printf("0\n");
        return;
    }
    while (p != header) {
        printf("%dx^%d", p->coeff, p->pow);
        p = p->next;
        if (p != header) printf(" + ");
    }
    printf("\n");
}

// Add two polynomials (POLY1 + POLY2) into POLYSUM
void addPoly(Node *h1, Node *h2, Node *h3) {
    Node *p1 = h1->next, *p2 = h2->next;
    while (p1 != h1 && p2 != h2) {
        if (p1->pow == p2->pow) {
            insertEnd(h3, p1->coeff + p2->coeff, p1->pow);
            p1 = p1->next;
            p2 = p2->next;
        } else if (p1->pow > p2->pow) {
            insertEnd(h3, p1->coeff, p1->pow);
            p1 = p1->next;
        } else {
            insertEnd(h3, p2->coeff, p2->pow);
            p2 = p2->next;
        }
    }
    while (p1 != h1) { insertEnd(h3, p1->coeff, p1->pow); p1 = p1->next; }
    while (p2 != h2) { insertEnd(h3, p2->coeff, p2->pow); p2 = p2->next; }
}

int main() {
    Node *poly1 = createHeader();
    Node *poly2 = createHeader();
    Node *polysum = createHeader();

    printf("--- Enter POLY1 ---\n");
    readPoly(poly1);
    printf("--- Enter POLY2 ---\n");
    readPoly(poly2);

    printf("\nPOLY1: ");
    display(poly1);
    printf("POLY2: ");
    display(poly2);

    addPoly(poly1, poly2, polysum);
    printf("POLYSUM: ");
    display(polysum);


    return 0;
}

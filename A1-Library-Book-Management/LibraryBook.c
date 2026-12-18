#include <stdio.h>
#include <stdlib.h>
struct Book
{
    int id;
    char title[30];
    char author[30];
    float price;
    int status;
};
struct Book *create(int n)
{
    struct Book *b = malloc(n * sizeof(struct Book));
    for(int i = 0; i < n; i++)
    {
        printf("\nEnter Book %d details\n", i + 1);
        printf("ID: ");
        scanf("%d", &b[i].id);
        printf("Title: ");
        scanf("%s", b[i].title);
        printf("Author: ");
        scanf("%s", b[i].author);
        printf("Price: ");
        scanf("%f", &b[i].price);
        b[i].status = 1;
    }
    return b;
}
struct Book *addBook(struct Book *b, int *n)
{
    b = realloc(b, (*n + 1) * sizeof(struct Book));
    printf("\nEnter new Book details\n");
    printf("ID: ");
    scanf("%d", &b[*n].id);
    printf("Title: ");
    scanf("%s", b[*n].title);
    printf("Author: ");
    scanf("%s", b[*n].author);

    printf("Price: ");
    scanf("%f", &b[*n].price);
    b[*n].status = 1;
    (*n)++;
    printf("\nBook added successfully\n");
    return b;
}
void display(struct Book *b, int n)
{
    for(int i = 0; i < n; i++)
    {
        printf("\nID: %d", b[i].id);
        printf("\nTitle: %s", b[i].title);
        printf("\nAuthor: %s", b[i].author);
        printf("\nPrice: %.2f", b[i].price);
        printf("\nStatus: %s\n", b[i].status ? "Available" : "Issued");
    }
}
void search(struct Book *b, int n)
{
    int id;
    printf("\nEnter Book ID: ");
    scanf("%d", &id);
    for(int i = 0; i < n; i++)
    {
        if(b[i].id == id)
        {
            printf("\nTitle: %s", b[i].title);
            printf("\nAuthor: %s", b[i].author);
            printf("\nPrice: %.2f\n", b[i].price);
            return;
        }
    }
    printf("\nBook not found\n");
}
void issueBook(struct Book *b, int n)
{
    int id;
    printf("\nEnter Book ID: ");
    scanf("%d", &id);
    for(int i = 0; i < n; i++)
    {
        if(b[i].id == id)
        {
            if(b[i].status)
            {
                b[i].status = 0;
                printf("\nBook issued successfully\n");
            }
            else
                printf("\nBook is already issued\n");
            return;
        }
    }

    printf("\nBook not found\n");
}
void returnBook(struct Book *b, int n)
{
    int id;
    printf("\nEnter Book ID: ");
    scanf("%d", &id);
    for(int i = 0; i < n; i++)
    {
        if(b[i].id == id)
        {
            if(!b[i].status)
            {
                b[i].status = 1;
                printf("\nBook returned successfully\n");
            }
            else
                printf("\nBook is already available\n");
            return;
        }
    }
    printf("\nBook not found\n");
}
int main()
{
    int n, choice;
    struct Book *b;
    printf("Enter number of books: ");
    scanf("%d", &n);
    b = create(n);
    do
    {
        printf("\n===== LIBRARY MENU =====");
        printf("\n1. Add Book");
        printf("\n2. Display Books");
        printf("\n3. Search Book");
        printf("\n4. Issue Book");
        printf("\n5. Return Book");
        printf("\n6. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1: b = addBook(b, &n); break;
            case 2: display(b, n); break;
            case 3: search(b, n); break;
            case 4: issueBook(b, n); break;
            case 5: returnBook(b, n); break;
            case 6: printf("\nThank you!\n"); break;
            default: printf("\nInvalid choice\n");
        }
    } while(choice != 6);
    free(b);

    return 0;}

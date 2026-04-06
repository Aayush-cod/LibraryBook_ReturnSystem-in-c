#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 10

typedef struct {
    int  id;
    char title[50];
    char author[40];
    int  isIssued;
    char issuedTo[40];
    int  issuedDay;   // day number book was issued (e.g. day 1, 2, 3...)
} Book;

Book library[MAX_BOOKS];
int totalBooks = 0;

void addBook() {
    if (totalBooks >= MAX_BOOKS) {
        printf("Library is full!\n");
        return;
    }

    Book *b = &library[totalBooks];
    b->id = totalBooks + 1;
    b->isIssued = 0;
    strcpy(b->issuedTo, "");

    printf("Enter book title: ");
    scanf(" %[^\n]", b->title);
    printf("Enter author name: ");
    scanf(" %[^\n]", b->author);

    totalBooks++;
    printf("Book added with ID %d.\n", b->id);
}

void viewBooks() {
    if (totalBooks == 0) {
        printf("No books in library.\n");
        return;
    }

    printf("\n%-4s %-30s %-20s %-10s %s\n",
           "ID", "Title", "Author", "Status", "Issued To");
    printf("------------------------------------------------------------------------\n");

    for (int i = 0; i < totalBooks; i++) {
        Book *b = &library[i];
        printf("%-4d %-30s %-20s %-10s %s\n",
               b->id,
               b->title,
               b->author,
               b->isIssued ? "Issued" : "Available",
               b->isIssued ? b->issuedTo : "-");
    }
}

void issueBook() {
    int id, day;
    printf("Enter Book ID to issue: ");
    scanf("%d", &id);

    if (id < 1 || id > totalBooks) {
        printf("Invalid Book ID.\n");
        return;
    }

    Book *b = &library[id - 1];

    if (b->isIssued) {
        printf("Book already issued to %s.\n", b->issuedTo);
        return;
    }

    printf("Enter student name: ");
    scanf(" %[^\n]", b->issuedTo);
    printf("Enter today's day number (e.g. 1): ");
    scanf("%d", &day);

    b->isIssued   = 1;
    b->issuedDay  = day;

    printf("Book \"%s\" issued to %s on day %d.\n", b->title, b->issuedTo, day);
}

void returnBook() {
    int id, returnDay;
    printf("Enter Book ID to return: ");
    scanf("%d", &id);

    if (id < 1 || id > totalBooks) {
        printf("Invalid Book ID.\n");
        return;
    }

    Book *b = &library[id - 1];

    if (!b->isIssued) {
        printf("This book was not issued.\n");
        return;
    }

    printf("Enter today's day number: ");
    scanf("%d", &returnDay);

    int daysHeld  = returnDay - b->issuedDay;
    int fine      = 0;
    int dueDays   = 7; // allowed days before fine

    if (daysHeld > dueDays)
        fine = (daysHeld - dueDays) * 5; // Rs. 5 per extra day

    printf("\nBook : %s\n", b->title);
    printf("Issued to : %s\n", b->issuedTo);
    printf("Days held : %d\n", daysHeld);

    if (fine > 0)
        printf("Fine      : Rs. %d (overdue by %d days)\n", fine, daysHeld - dueDays);
    else
        printf("No fine. Returned on time.\n");

    // Reset the book
    b->isIssued  = 0;
    strcpy(b->issuedTo, "");
    b->issuedDay = 0;

    printf("Book returned successfully.\n");
}

int main() {
    int choice;
    do {
        printf("\n===== LIBRARY SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. View All Books\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook();    break;
            case 2: viewBooks();  break;
            case 3: issueBook();  break;
            case 4: returnBook(); break;
            case 5: printf("Goodbye!\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}
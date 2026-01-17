#include <stdio.h>
#include <string.h>
#include "library.h"

void addBook() {
    struct Book b;
    FILE *fp = fopen("books.txt", "a");

    printf("Enter Book ID: ");
    scanf("%d", &b.id);

    printf("Enter Book Title: ");
    scanf(" %[^\n]", b.title);

    printf("Enter Author Name: ");
    scanf(" %[^\n]", b.author);

    printf("Enter Quantity: ");
    scanf("%d", &b.quantity);

    fprintf(fp, "%d|%s|%s|%d\n", b.id, b.title, b.author, b.quantity);
    fclose(fp);

    printf("Book added successfully!\n");
}

void displayBooks() {
    struct Book b;
    FILE *fp = fopen("books.txt", "r");

    if (fp == NULL) {
        printf("No books available.\n");
        return;
    }

    printf("\nID\tTitle\t\tAuthor\t\tQuantity\n");

    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%d\n",
                  &b.id, b.title, b.author, &b.quantity) == 4) {
        printf("%d\t%s\t\t%s\t\t%d\n",
               b.id, b.title, b.author, b.quantity);
    }

    fclose(fp);
}

void searchBook() {
    struct Book b;
    int id, found = 0;
    FILE *fp = fopen("books.txt", "r");

    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%d\n",
                  &b.id, b.title, b.author, &b.quantity) == 4) {
        if (b.id == id) {
            printf("Book Found!\n");
            printf("Title: %s\nAuthor: %s\nQuantity: %d\n",
                   b.title, b.author, b.quantity);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Book not found.\n");

    fclose(fp);
}

void issueBook() {
    struct Book b;
    int id;
    FILE *fp = fopen("books.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("Enter Book ID to issue: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%d\n",
                  &b.id, b.title, b.author, &b.quantity) == 4) {
        if (b.id == id && b.quantity > 0) {
            b.quantity--;
            printf("Book issued successfully!\n");
        }
        fprintf(temp, "%d|%s|%s|%d\n",
                b.id, b.title, b.author, b.quantity);
    }

    fclose(fp);
    fclose(temp);

    remove("books.txt");
    rename("temp.txt", "books.txt");
}

void returnBook() {
    struct Book b;
    int id;
    FILE *fp = fopen("books.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("Enter Book ID to return: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%d\n",
                  &b.id, b.title, b.author, &b.quantity) == 4) {
        if (b.id == id) {
            b.quantity++;
            printf("Book returned successfully!\n");
        }
        fprintf(temp, "%d|%s|%s|%d\n",
                b.id, b.title, b.author, b.quantity);
    }

    fclose(fp);
    fclose(temp);

    remove("books.txt");
    rename("temp.txt", "books.txt");
}

void deleteBook() {
    struct Book b;
    int id;
    FILE *fp = fopen("books.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("Enter Book ID to delete: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%d\n",
                  &b.id, b.title, b.author, &b.quantity) == 4) {
        if (b.id != id) {
            fprintf(temp, "%d|%s|%s|%d\n",
                    b.id, b.title, b.author, b.quantity);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("books.txt");
    rename("temp.txt", "books.txt");

    printf("Book deleted successfully!\n");
}

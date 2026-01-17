#ifndef LIBRARY_H
#define LIBRARY_H

struct Book {
    int id;
    char title[50];
    char author[50];
    int quantity;
};

void addBook();
void displayBooks();
void searchBook();
void issueBook();
void returnBook();
void deleteBook();

#endif

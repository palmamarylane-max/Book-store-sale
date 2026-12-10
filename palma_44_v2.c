/*
Student Name: marylane M. palma
Section: BSIT 1A
Project Title: Bookstore Sales

PHASE 2 - Array of Structures and Pointers
*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100
#define LEN 100

typedef struct {
    char title[LEN];
    char author[LEN];
    int copies;
    float price;
} Book;

void readText(const char *prompt, char text[], int size);
int readInt(const char *prompt, int min);
float readFloat(const char *prompt, float min);
int containsIgnoreCase(const char *text, const char *key);
void displayBooks(const Book *items, int count);
void addBook(Book *items, int *count);
void updateBook(Book *items, int count);
void deleteBook(Book *items, int *count);
void searchBook(const Book *items, int count);
void sortBooks(Book *items, int count);
void showBestSeller(const Book *items, int count);
void showRevenue(const Book *items, int count);

int main(void) {
    Book items[MAX] = {
        {"Noli Me Tangere", "Jose Rizal", 12, 250.00f},
        {"El Filibusterismo", "Jose Rizal", 9, 280.00f},
        {"The Little Prince", "Antoine de Saint-Exupery", 15, 320.00f},
        {"Atomic Habits", "James Clear", 20, 450.00f},
        {"The Alchemist", "Paulo Coelho", 7, 300.00f}
    };
    int count = 5, choice;

    do {
        printf("\n========== BOOKSTORE SALES ==========\n");
        printf("1. Add Book\n2. Display All Books\n3. Update Book\n");
        printf("4. Delete Book\n5. Search Book\n6. Sort by Copies Sold\n");
        printf("7. Best-Selling Book\n8. Total Revenue\n0. Exit\n");
        choice = readInt("Enter choice: ", 0);

        switch (choice) {
            case 1: addBook(items, &count); break;
            case 2: displayBooks(items, count); break;
            case 3: updateBook(items, count); break;
            case 4: deleteBook(items, &count); break;
            case 5: searchBook(items, count); break;
            case 6: sortBooks(items, count); break;
            case 7: showBestSeller(items, count); break;
            case 8: showRevenue(items, count); break;
            case 0: printf("Thank you for using the program!\n"); break;
            default: printf("Invalid menu choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

/* Reads text with spaces and removes the newline. */
void readText(const char *prompt, char text[], int size) {
    printf("%s", prompt);
    if (fgets(text, size, stdin) != NULL)
        text[strcspn(text, "\n")] = '\0';
}

/* Reads a non-negative whole number. */
int readInt(const char *prompt, int min) {
    char line[100], extra;
    int value;
    while (1) {
        readText(prompt, line, sizeof(line));
        if (sscanf(line, " %d %c", &value, &extra) == 1 && value >= min)
            return value;
        printf("Invalid input. Enter a whole number not less than %d.\n", min);
    }
}

/* Reads a non-negative price. */
float readFloat(const char *prompt, float min) {
    char line[100], extra;
    float value;
    while (1) {
        readText(prompt, line, sizeof(line));
        if (sscanf(line, " %f %c", &value, &extra) == 1 && value >= min)
            return value;
        printf("Invalid input. Enter a valid price not less than %.2f.\n", min);
    }
}

/* Checks for a partial, case-insensitive match. */
int containsIgnoreCase(const char *text, const char *key) {
    int i, j;
    if (key[0] == '\0') return 1;
    for (i = 0; text[i] != '\0'; i++) {
        for (j = 0; key[j] != '\0' && text[i + j] != '\0' &&
             tolower((unsigned char)text[i + j]) == tolower((unsigned char)key[j]); j++) {}
        if (key[j] == '\0') return 1;
    }
    return 0;
}

/* Displays every book using aligned columns. */
void displayBooks(const Book *items, int count) {
    int i;
    if (count == 0) { printf("No book records available.\n"); return; }
    printf("\n%-4s %-25s %-25s %10s %12s\n", "No.", "Book Title", "Author", "Copies", "Price");
    printf("-------------------------------------------------------------------------------\n");
    for (i = 0; i < count; i++)
        printf("%-4d %-25.25s %-25.25s %10d %12.2f\n",
               i + 1, items[i].title, items[i].author, items[i].copies, items[i].price);
}

/* Adds a record through a pointer and updates the record count through its address. */
void addBook(Book *items, int *count) {
    Book *newBook;
    if (*count >= MAX) { printf("Book list is full. Cannot add another record.\n"); return; }
    newBook = &items[*count];
    readText("Book title: ", newBook->title, LEN);
    readText("Author: ", newBook->author, LEN);
    if (newBook->title[0] == '\0' || newBook->author[0] == '\0') {
        printf("Title and author cannot be empty. Record not added.\n");
        return;
    }
    newBook->copies = readInt("Copies sold: ", 0);
    newBook->price = readFloat("Price per copy: ", 0.0f);
    (*count)++;
    printf("Book record added successfully.\n");
}

/* Updates a selected record using the structure pointer operator. */
void updateBook(Book *items, int count) {
    int pos;
    Book *selected;
    if (count == 0) { printf("No records to update.\n"); return; }
    displayBooks(items, count);
    pos = readInt("Enter book number to update: ", 1);
    if (pos > count) { printf("Book number is outside the allowed range.\n"); return; }
    selected = &items[pos - 1];
    readText("New book title: ", selected->title, LEN);
    readText("New author: ", selected->author, LEN);
    if (selected->title[0] == '\0' || selected->author[0] == '\0') {
        printf("Title and author cannot be empty. Please update this record again.\n");
        return;
    }
    selected->copies = readInt("New copies sold: ", 0);
    selected->price = readFloat("New price per copy: ", 0.0f);
    printf("Book record updated.\n");
}

/* Deletes a record and shifts the remaining structures left. */
void deleteBook(Book *items, int *count) {
    int pos, i;
    if (*count == 0) { printf("No records to delete.\n"); return; }
    displayBooks(items, *count);
    pos = readInt("Enter book number to delete: ", 1);
    if (pos > *count) { printf("Book number is outside the allowed range.\n"); return; }
    for (i = pos - 1; i < *count - 1; i++)
        items[i] = items[i + 1];
    (*count)--;
    printf("Book record deleted.\n");
}

/* Searches titles and authors using a partial, case-insensitive keyword. */
void searchBook(const Book *items, int count) {
    char key[LEN];
    int i, found = 0;
    if (count == 0) { printf("No records to search.\n"); return; }
    readText("Enter title or author keyword: ", key, LEN);
    for (i = 0; i < count; i++) {
        if (containsIgnoreCase(items[i].title, key) || containsIgnoreCase(items[i].author, key)) {
            printf("%d. %s | %s | Copies sold: %d | Price: %.2f\n",
                   i + 1, items[i].title, items[i].author, items[i].copies, items[i].price);
            found = 1;
        }
    }
    if (!found) printf("No matching book found.\n");
}

/* Sorts whole structures so all fields remain together. */
void sortBooks(Book *items, int count) {
    int i, j;
    Book temp;
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (items[j].copies < items[j + 1].copies) {
                temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
    printf("Books sorted by copies sold (highest to lowest).\n");
    displayBooks(items, count);
}

/* Finds the book with the highest number of copies sold. */
void showBestSeller(const Book *items, int count) {
    int i, best = 0;
    if (count == 0) { printf("No book records available.\n"); return; }
    for (i = 1; i < count; i++)
        if (items[i].copies > items[best].copies) best = i;
    printf("Best-selling book: %s by %s (%d copies sold).\n",
           items[best].title, items[best].author, items[best].copies);
}

/* Computes total revenue using copies sold multiplied by price. */
void showRevenue(const Book *items, int count) {
    int i;
    double total = 0;
    for (i = 0; i < count; i++)
        total += (double)items[i].copies * items[i].price;
    printf("Total revenue: %.2f\n", total);
}

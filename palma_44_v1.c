/*
Student Name:Marylane M. Palma
Section: BSIT 1A
Project Title: Bookstore Sales
PHASE 1 - Parallel Arrays
*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100
#define LEN 100

char titles[MAX][LEN], authors[MAX][LEN];
int copies[MAX], count = 5;
float prices[MAX];

void readText(const char *prompt, char text[], int size);
int readInt(const char *prompt, int min);
float readFloat(const char *prompt, float min);
int containsIgnoreCase(const char *text, const char *key);
void displayBooks(void);
void addBook(void);
void updateBook(void);
void deleteBook(void);
void searchBook(void);
void sortBooks(void);
void showBestSeller(void);
void showRevenue(void);

int main(void) {
    int choice;

    strcpy(titles[0], "Noli Me Tangere"); strcpy(authors[0], "Jose Rizal"); copies[0] = 12; prices[0] = 250.00f;
    strcpy(titles[1], "El Filibusterismo"); strcpy(authors[1], "Jose Rizal"); copies[1] = 9; prices[1] = 280.00f;
    strcpy(titles[2], "The Little Prince"); strcpy(authors[2], "Antoine de Saint-Exupery"); copies[2] = 15; prices[2] = 320.00f;
    strcpy(titles[3], "Atomic Habits"); strcpy(authors[3], "James Clear"); copies[3] = 20; prices[3] = 450.00f;
    strcpy(titles[4], "The Alchemist"); strcpy(authors[4], "Paulo Coelho"); copies[4] = 7; prices[4] = 300.00f;

    do {
        printf("\n========== BOOKSTORE SALES ==========\n");
        printf("1. Add Book\n2. Display All Books\n3. Update Book\n");
        printf("4. Delete Book\n5. Search Book\n6. Sort by Copies Sold\n");
        printf("7. Best-Selling Book\n8. Total Revenue\n0. Exit\n");
        choice = readInt("Enter choice: ", 0);

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: updateBook(); break;
            case 4: deleteBook(); break;
            case 5: searchBook(); break;
            case 6: sortBooks(); break;
            case 7: showBestSeller(); break;
            case 8: showRevenue(); break;
            case 0: printf("Thank you for using the program!\n"); break;
            default: printf("Invalid menu choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

/* Reads text with spaces and removes the newline. */
void readText(const char *prompt, char text[], int size) {
    printf("%s", prompt);
    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    }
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

/* Displays all saved book records in aligned columns. */
void displayBooks(void) {
    int i;
    if (count == 0) { printf("No book records available.\n"); return; }
    printf("\n%-4s %-25s %-25s %10s %12s\n", "No.", "Book Title", "Author", "Copies", "Price");
    printf("-------------------------------------------------------------------------------\n");
    for (i = 0; i < count; i++)
        printf("%-4d %-25.25s %-25.25s %10d %12.2f\n",
               i + 1, titles[i], authors[i], copies[i], prices[i]);
}

/* Adds one book at the end of the arrays. */
void addBook(void) {
    if (count >= MAX) { printf("Book list is full. Cannot add another record.\n"); return; }
    readText("Book title: ", titles[count], LEN);
    readText("Author: ", authors[count], LEN);
    copies[count] = readInt("Copies sold: ", 0);
    prices[count] = readFloat("Price per copy: ", 0.0f);
    if (titles[count][0] == '\0' || authors[count][0] == '\0') {
        printf("Title and author cannot be empty. Record not added.\n");
        return;
    }
    count++;
    printf("Book record added successfully.\n");
}

/* Updates the selected book record. */
void updateBook(void) {
    int pos;
    if (count == 0) { printf("No records to update.\n"); return; }
    displayBooks();
    pos = readInt("Enter book number to update: ", 1);
    if (pos > count) { printf("Book number is outside the allowed range.\n"); return; }
    pos--;
    readText("New book title: ", titles[pos], LEN);
    readText("New author: ", authors[pos], LEN);
    copies[pos] = readInt("New copies sold: ", 0);
    prices[pos] = readFloat("New price per copy: ", 0.0f);
    if (titles[pos][0] == '\0' || authors[pos][0] == '\0')
        printf("Warning: title and author should not be empty.\n");
    else
        printf("Book record updated.\n");
}

/* Deletes a record and shifts the remaining array elements left. */
void deleteBook(void) {
    int pos, i;
    if (count == 0) { printf("No records to delete.\n"); return; }
    displayBooks();
    pos = readInt("Enter book number to delete: ", 1);
    if (pos > count) { printf("Book number is outside the allowed range.\n"); return; }
    pos--;
    for (i = pos; i < count - 1; i++) {
        strcpy(titles[i], titles[i + 1]);
        strcpy(authors[i], authors[i + 1]);
        copies[i] = copies[i + 1];
        prices[i] = prices[i + 1];
    }
    count--;
    printf("Book record deleted.\n");
}

/* Searches title or author using a partial, case-insensitive keyword. */
void searchBook(void) {
    char key[LEN];
    int i, found = 0;
    if (count == 0) { printf("No records to search.\n"); return; }
    readText("Enter title or author keyword: ", key, LEN);
    for (i = 0; i < count; i++) {
        if (containsIgnoreCase(titles[i], key) || containsIgnoreCase(authors[i], key)) {
            printf("%d. %s | %s | Copies sold: %d | Price: %.2f\n",
                   i + 1, titles[i], authors[i], copies[i], prices[i]);
            found = 1;
        }
    }
    if (!found) printf("No matching book found.\n");
}

/* Sorts records from highest to lowest copies sold, keeping fields paired. */
void sortBooks(void) {
    int i, j, tempCopies;
    float tempPrice;
    char tempText[LEN];
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (copies[j] < copies[j + 1]) {
                tempCopies = copies[j]; copies[j] = copies[j + 1]; copies[j + 1] = tempCopies;
                tempPrice = prices[j]; prices[j] = prices[j + 1]; prices[j + 1] = tempPrice;
                strcpy(tempText, titles[j]); strcpy(titles[j], titles[j + 1]); strcpy(titles[j + 1], tempText);
                strcpy(tempText, authors[j]); strcpy(authors[j], authors[j + 1]); strcpy(authors[j + 1], tempText);
            }
        }
    }
    printf("Books sorted by copies sold (highest to lowest).\n");
    displayBooks();
}

/* Finds the book with the highest number of copies sold. */
void showBestSeller(void) {
    int i, best;
    if (count == 0) { printf("No book records available.\n"); return; }
    best = 0;
    for (i = 1; i < count; i++)
        if (copies[i] > copies[best]) best = i;
    printf("Best-selling book: %s by %s (%d copies sold).\n",
           titles[best], authors[best], copies[best]);
}

/* Computes total sales revenue from copies sold multiplied by price. */
void showRevenue(void) {
    int i;
    double total = 0;
    for (i = 0; i < count; i++)
        total += (double)copies[i] * prices[i];
    printf("Total revenue: %.2f\n", total);
}

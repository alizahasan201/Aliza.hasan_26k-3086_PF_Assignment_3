#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[100];
    float price;
    int quantity;
};

struct Book *allocateBooks(int n)
{
    return malloc(n * sizeof(struct Book));
}

void inputBooks(struct Book *books, int n)
{
    char line[120];
    int i, quantity;

    for (i = 0; i < n; i++) {
        /* A quantity of -1 marks a book whose input is incomplete. */
        books[i].quantity = -1;
        printf("\nBook %d\n", i + 1);

        printf("ID: ");
        if (fgets(line, sizeof(line), stdin) == NULL ||
            sscanf(line, "%d", &books[i].id) != 1) {
            return;
        }

        printf("Title: ");
        if (fgets(line, sizeof(line), stdin) == NULL ||
            strchr(line, '\n') == NULL) {
            return;
        }
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0' || strlen(line) >= sizeof(books[i].title)) {
            return;
        }
        strcpy(books[i].title, line);

        printf("Price: ");
        if (fgets(line, sizeof(line), stdin) == NULL ||
            sscanf(line, "%f", &books[i].price) != 1 ||
            books[i].price < 0) {
            return;
        }

        printf("Quantity: ");
        if (fgets(line, sizeof(line), stdin) == NULL ||
            sscanf(line, "%d", &quantity) != 1 || quantity < 0) {
            return;
        }
        books[i].quantity = quantity;
    }
}

void displayBooks(struct Book *books, int n)
{
    int i, titleWidth = 24;
    int titleLength;

    for (i = 0; i < n; i++) {
        titleLength = (int)strlen(books[i].title);
        if (titleLength > titleWidth) {
            titleWidth = titleLength;
        }
    }

    printf("\n%-6s %-*s %10s %8s\n", "ID", titleWidth, "Title", "Price", "Qty");
    for (i = 0; i < n; i++) {
        printf("%-6d %-*s %10.2f %8d\n", books[i].id, titleWidth,
               books[i].title, books[i].price, books[i].quantity);
    }
}

float calculateTotalValue(struct Book *books, int n)
{
    float total = 0;
    int i;

    for (i = 0; i < n; i++) {
        total = total + books[i].price * books[i].quantity;
    }

    return total;
}

int findMostExpensive(struct Book *books, int n)
{
    int highest = 0;
    int i;

    for (i = 1; i < n; i++) {
        if (books[i].price > books[highest].price) {
            highest = i;
        }
    }

    return highest;
}

float calculateMedianPrice(struct Book *books, int n)
{
    float *prices = malloc(n * sizeof(float));
    float temp, median;
    int i, j, middle;

    if (prices == NULL) {
        return -1;
    }

    for (i = 0; i < n; i++) {
        prices[i] = books[i].price;
    }

    /* Bubble sort compares neighboring prices in the temporary array. */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (prices[j] > prices[j + 1]) {
                temp = prices[j];
                prices[j] = prices[j + 1];
                prices[j + 1] = temp;
            }
        }
    }

    middle = n / 2;
    if (n % 2 == 1) {
        median = prices[middle];
    } else {
        median = (prices[middle - 1] + prices[middle]) / 2;
    }

    free(prices);
    return median;
}

float calculateReorderCost(struct Book *books, int n, int *reorderCount)
{
    float total = 0;
    float cost;
    int i, copies;

    *reorderCount = 0;

    for (i = 0; i < n; i++) {
        if (books[i].quantity < 5) {
            copies = 10 - books[i].quantity;
            cost = copies * books[i].price * 0.80f;
            printf("%s - order %d copies - Rs. %.2f\n",
                   books[i].title, copies, cost);

            total = total + cost;
            *reorderCount = *reorderCount + 1;
        }
    }

    return total;
}

int main(void)
{
    struct Book *books;
    char line[120], extra;
    int n, i, highest, reorderCount;
    float median, reorderCost;

    while (1) {
        printf("Number of books: ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 1;
        }
        if (sscanf(line, "%d %c", &n, &extra) == 1 && n > 0) {
            break;
        }
        printf("Please enter a positive whole number.\n");
    }

    books = allocateBooks(n);
    if (books == NULL) {
        printf("Could not allocate memory for the books.\n");
        return 1;
    }

    inputBooks(books, n);
    for (i = 0; i < n; i++) {
        if (books[i].quantity == -1) {
            printf("Missing or invalid details for book %d.\n", i + 1);
            free(books);
            return 1;
        }
    }

    displayBooks(books, n);
    printf("\nTotal inventory value: Rs. %.2f\n", calculateTotalValue(books, n));

    highest = findMostExpensive(books, n);
    printf("Most expensive book: %s (Rs. %.2f)\n",
           books[highest].title, books[highest].price);

    median = calculateMedianPrice(books, n);
    if (median < 0) {
        printf("Could not allocate memory to calculate the median.\n");
        free(books);
        return 1;
    }
    printf("Median price: Rs. %.2f\n", median);

    printf("\nReorder report (stock below 5, restock to 10 copies):\n");
    reorderCost = calculateReorderCost(books, n, &reorderCount);

    if (reorderCount == 0) {
        printf("No books need to be reordered.\n");
    }
    printf("Books to reorder: %d\n", reorderCount);
    printf("Total reorder cost: Rs. %.2f\n", reorderCost);

    free(books);
    return 0;
}

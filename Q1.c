#include <stdio.h>
#include <string.h>

int MAX = 100;
void addBook(int isbns[], char titles[][50], float prices[], int qty[], int *count);
void sellBook(int isbns[], char titles[][50], float prices[], int qty[], int count);
void lowStock(int isbns[], char titles[][50], float prices[], int qty[], int count);
int findBook(int isbns[], int count, int isbn);

int main() {
    int isbns[100];
    char titles[100][50];
    float prices[100];
    int qty[100];
    int count = 0;
    int choice;

    do {
        printf(" Liberty Books \n");
        printf("1. Add Book\n");
        printf("2. Sell Book\n");
        printf("3. Low Stock Report\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook(isbns, titles, prices, qty, &count);
                break;
            case 2:
                sellBook(isbns, titles, prices, qty, count);
                break;
            case 3:
                lowStock(isbns, titles, prices, qty, count);
                break;
            case 4:
                printf("Exiting..\n");
                break;
            default:
                printf("wrong choice\n");
        }
    } while (choice != 4);
}

void addBook(int isbns[], char titles[][50], float prices[], int qty[], int *count) {
    int isbn;
    if (*count >= MAX) {
        printf("no space left\n");
        return;
    }

    printf("Enter ISBN: ");
    scanf("%d", &isbn);

    if (findBook(isbns, *count, isbn) != -1) {
        printf("already exists\n");
        return;
    }

    isbns[*count] = isbn;
    printf("Enter title (one word only): ");
    scanf("%s", titles[*count]);
    printf("Enter price: ");
    scanf("%f", &prices[*count]);
    printf("Enter quantity: ");
    scanf("%d", &qty[*count]);

    (*count)++;
    printf("book added\n");
}

void sellBook(int isbns[], char titles[][50], float prices[], int qty[], int count) {
    if (count == 0) {
        printf("no books\n");
        return;
    }

    int isbn, sold;
    printf("Enter ISBN: ");
    scanf("%d", &isbn);

    int i = findBook(isbns, count, isbn);
    if (i == -1) {
        printf("not found\n");
        return;
    }

    printf("Enter copies sold: ");
    scanf("%d", &sold);

    if (qty[i] < sold) {
        printf("not enough stock\n");
        return;
    }

    qty[i] -= sold;
    printf("sale done. left: %d\n", qty[i]);
}

void lowStock(int isbns[], char titles[][50], float prices[], int qty[], int count) {
    int i,found = 0;
    printf("Low Stock Books:\n");
    for ( i = 0; i < count; i++) {
        if (qty[i] < 5) {
            printf("ISBN: %d | %s | Rs %f | Qty: %d\n", isbns[i], titles[i], prices[i], qty[i]);
            found = 1;
        }
    }
    if (found==0)
        printf("none low\n");
}

int findBook(int isbns[], int count, int isbn) {
	int i;
    for (i = 0; i < count; i++) {
        if (isbns[i] == isbn)
            return i;
    }
    return -1;
}


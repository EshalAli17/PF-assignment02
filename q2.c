#include <stdio.h>
#include <string.h>

int MAX=100;

void customerInfo(char name[], char cnic[]);
void showInventory(int code[], int qty[], int price[], int count);
void addToCart(int code[], int qty[], int price[], int cartCode[], int cartQty[], int *cartCount, int count);
void updateInventory(int code[], int qty[], int cartCode[], int cartQty[], int cartCount, int count);
float totalBill(int cartCode[], int cartQty[], int price[], int count, int cartCount, int code[]);
void showInvoice(char name[], char cnic[], float bill, float discount);

int main() {
    int code[4] = {1, 2, 3, 4};
    int qty[4] = {50, 10, 20, 8};
    int price[4] = {100, 200, 300, 150};
    int count = 4;

    int cartCode[MAX];
    int cartQty[MAX];
    int cartCount = 0;

    char name[50];
    char cnic[20];
    float bill = 0, discount = 0;
    int choice;

    do {
        printf("\n Supermarket Menu \n");
        printf("1. Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Update Inventory\n");
        printf("5. Display Total Bill\n");
        printf("6. Show Invoice\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                customerInfo(name, cnic);
                break;
            case 2:
                showInventory(code, qty, price, count);
                break;
            case 3:
                addToCart(code, qty, price, cartCode, cartQty, &cartCount, count);
                break;
            case 4:
                updateInventory(code, qty, cartCode, cartQty, cartCount, count);
                break;
            case 5:
                bill = totalBill(cartCode, cartQty, price, count, cartCount, code);
                printf("Total Bill: %.2f\n", bill);
                {
                    char promo[20];
                    printf("Enter promocode (if any): ");
                    scanf("%19s", promo);
                    if (strcmp(promo, "Eid2025") == 0) {
                        discount = bill * 0.25f;
                        bill = bill - discount;
                        printf("Promo applied! 25%% off\n");
                    } else {
                        printf("No discount applied.\n");
                    }
                }
                printf("Final Bill: %.2f\n", bill);
                break;
            case 6:
                showInvoice(name, cnic, bill, discount);
                break;
            case 7:
                printf("Exiting system...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 7);

    return 0;
}

void customerInfo(char name[], char cnic[]) {
    printf("Enter customer name: ");
    scanf(" %49[^\n]", name);
    printf("Enter CNIC: ");
    scanf("%19s", cnic);
    printf("Customer info saved.\n");
}

void showInventory(int code[], int qty[], int price[], int count) {
    int i;
    printf("\nProduct code\tQuantity\tPrice\n");
    for (i = 0; i < count; i++) {
        printf("%03d\t\t%d\t\t%d\n", code[i], qty[i], price[i]);
    }
}

void addToCart(int code[], int qty[], int price[], int cartCode[], int cartQty[], int *cartCount, int count) {
    int c, q, i, found = 0;
    printf("Enter product code: ");
    scanf("%d", &c);

    for (i = 0; i < count; i++) {
        if (code[i] == c) {
            found = 1;
            printf("Enter quantity: ");
            scanf("%d", &q);
            if (q > qty[i]) {
                printf("Not enough stock.\n");
                return;
            }
            cartCode[*cartCount] = c;
            cartQty[*cartCount] = q;
            (*cartCount)++;
            printf("Added to cart.\n");
            return;
        }
    }
    if (!found)
        printf("Invalid product code.\n");
}

void updateInventory(int code[], int qty[], int cartCode[], int cartQty[], int cartCount, int count) {
    int i, j;
    for (i = 0; i < cartCount; i++) {
        for (j = 0; j < count; j++) {
            if (cartCode[i] == code[j]) {
                qty[j] -= cartQty[i];
            }
        }
    }
    printf("Inventory updated.\n");
}

float totalBill(int cartCode[], int cartQty[], int price[], int count, int cartCount, int code[]) {
    float total = 0.0;
    int i, j;
    for (i = 0; i < cartCount; i++) {
        for (j = 0; j < count; j++) {
            if (cartCode[i] == code[j]) {
                total += cartQty[i] * price[j];
            }
        }
    }
    return total;
}

void showInvoice(char name[], char cnic[], float bill, float discount) {
    printf("\n Invoice \n");
    printf("Customer Name: %s\n", name);
    printf("CNIC: %s\n", cnic);
    if (discount > 0.0f)
        printf("Discount: %.2f\n", discount);
    else
        printf("No discount applied.\n");
    printf("Final Bill: %.2f\n", bill);
}


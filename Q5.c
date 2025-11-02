#include <stdio.h>

void encodeMessage(char message[]);
void decodeMessage(char message[]);
void reverseString(char str[]);

int main() {
    char message[200];
    int choice;

    do {
        printf(" TCS Secure Message Tool \n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter message to encode (no spaces): ");
                scanf("%s", message);
                encodeMessage(message);
                break;
            case 2:
                printf("Enter message to decode (no spaces): ");
                scanf("%s", message);
                decodeMessage(message);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 3);

    return 0;
}

void reverseString(char str[]) {
    int i = 0, j = 0;
    char temp;

    while (str[j] != '\0') {
        j++;
    }
    j--; 

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

void encodeMessage(char message[]) {
    int i;
    reverseString(message); 

    for (i = 0; message[i] != '\0'; i++) {
        message[i] = message[i] ^ (1 << 1);
        message[i] = message[i] ^ (1 << 4);
    }

    printf("Encoded Message: %s\n", message);
}

void decodeMessage(char message[]) {
    int i;

    for (i = 0; message[i] != '\0'; i++) {
        message[i] = message[i] ^ (1 << 1);
        message[i] = message[i] ^ (1 << 4);
    }

    reverseString(message);

    printf("Decoded Message: %s\n", message);
}


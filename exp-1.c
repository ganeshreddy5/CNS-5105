#include <stdio.h>
#include <ctype.h>

void shift(char *s, int k) {
    for (; *s; s++) {
        if (isupper(*s)) *s = (*s - 'A' + k + 26) % 26 + 'A';
        else if (islower(*s)) *s = (*s - 'a' + k + 26) % 26 + 'a';
    }
}

int main() {
    char text[200];
    int k, choice;

    printf("Enter text: ");
    fgets(text, sizeof text, stdin);

    printf("Enter key (1-25): ");
    scanf("%d", &k);
    if (k < 1 || k > 25) {
        printf("Key must be between 1 and 25\n");
        return 1;
    }

    printf("1. Encrypt\n2. Decrypt\n3. Try all keys\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        shift(text, k);
        printf("Encrypted: %s", text);
    } else if (choice == 2) {
        shift(text, -k);
        printf("Decrypted: %s", text);
    } else {
        for (int i = 1; i <= 25; i++) {
            char copy[200];
            int j = 0;
            while ((copy[j] = text[j])) j++;
            shift(copy, -i);
            printf("k=%2d: %s", i, copy);
        }
    }
    return 0;
}

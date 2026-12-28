#include <stdio.h>
#include <ctype.h>
#include <string.h>

void process(char *s, char *key, int dir) {
    int j = 0, m = strlen(key);
    for (; *s; s++) {
        if (!isalpha(*s)) continue;
        int k = toupper(key[j % m]) - 'A';
        char base = isupper(*s) ? 'A' : 'a';
        *s = (*s - base + dir * k + 26) % 26 + base;
        j++;
    }
}

int main() {
    char text[200], key[50];
    int choice;

    printf("Enter key (letters only): ");
    scanf("%49s", key);
    for (int i = 0; key[i]; i++)
        if (!isalpha(key[i])) {
            printf("Key must contain letters only\n");
            return 1;
        }

    getchar();
    printf("Enter text: ");
    fgets(text, sizeof text, stdin);

    printf("1. Encrypt\n2. Decrypt\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        process(text, key, 1);
        printf("Encrypted: %s", text);
    } else {
        process(text, key, -1);
        printf("Decrypted: %s", text);
    }
    return 0;
}

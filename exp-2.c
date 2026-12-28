#include <stdio.h>
#include <ctype.h>
#include <string.h>

int valid(char *key) {
    int seen[26] = {0};
    if (strlen(key) != 26) return 0;
    for (int i = 0; i < 26; i++) {
        if (!isalpha(key[i])) return 0;
        int c = toupper(key[i]) - 'A';
        if (seen[c]) return 0;
        seen[c] = 1;
    }
    return 1;
}

void encrypt(char *s, char *key) {
    for (; *s; s++) {
        if (isupper(*s)) *s = toupper(key[*s - 'A']);
        else if (islower(*s)) *s = tolower(key[*s - 'a']);
    }
}

void decrypt(char *s, char *key) {
    char rev[26];
    for (int i = 0; i < 26; i++) rev[toupper(key[i]) - 'A'] = 'A' + i;
    for (; *s; s++) {
        if (isupper(*s)) *s = rev[*s - 'A'];
        else if (islower(*s)) *s = tolower(rev[*s - 'a']);
    }
}

int main() {
    char text[200], key[40];
    int choice;

    printf("Enter 26-letter key (e.g. QWERTYUIOPASDFGHJKLZXCVBNM): ");
    scanf("%39s", key);
    if (!valid(key)) {
        printf("Key must contain each letter exactly once\n");
        return 1;
    }

    getchar();
    printf("Enter text: ");
    fgets(text, sizeof text, stdin);

    printf("1. Encrypt\n2. Decrypt\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        encrypt(text, key);
        printf("Encrypted: %s", text);
    } else {
        decrypt(text, key);
        printf("Decrypted: %s", text);
    }
    return 0;
}

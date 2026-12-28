#include <stdio.h>
#include <ctype.h>

int gcd(int x, int y) { return y ? gcd(y, x % y) : x; }

int inverse(int a) {
    for (int i = 1; i < 26; i++)
        if (a * i % 26 == 1) return i;
    return 0;
}

void process(char *s, int a, int b, int decrypt) {
    int inv = inverse(a);
    for (; *s; s++) {
        if (!isalpha(*s)) continue;
        char base = isupper(*s) ? 'A' : 'a';
        int p = *s - base;
        int r = decrypt ? inv * (p - b + 26) % 26 : (a * p + b) % 26;
        *s = r + base;
    }
}

int main() {
    char text[200];
    int a, b, choice;

    printf("Allowed values of a: ");
    for (int i = 1; i < 26; i++)
        if (gcd(i, 26) == 1) printf("%d ", i);
    printf("\n");

    printf("Enter a and b: ");
    scanf("%d %d", &a, &b);
    if (gcd(a, 26) != 1) {
        printf("a = %d is not allowed: gcd(%d, 26) = %d, so the cipher is not one-to-one\n", a, a, gcd(a, 26));
        return 1;
    }
    b = ((b % 26) + 26) % 26;

    getchar();
    printf("Enter text: ");
    fgets(text, sizeof text, stdin);

    printf("1. Encrypt\n2. Decrypt\nChoice: ");
    scanf("%d", &choice);

    process(text, a, b, choice == 2);
    printf("%s: %s", choice == 2 ? "Decrypted" : "Encrypted", text);
    return 0;
}

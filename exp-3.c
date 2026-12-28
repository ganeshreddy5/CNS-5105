#include <stdio.h>
#include <ctype.h>
#include <string.h>

char grid[5][5];

void build(char *key) {
    int used[26] = {0}, n = 0;
    used['J' - 'A'] = 1;
    char all[100] = "";
    strcat(all, key);
    strcat(all, "ABCDEFGHIKLMNOPQRSTUVWXYZ");
    for (int i = 0; all[i]; i++) {
        char c = toupper(all[i]);
        if (c == 'J') c = 'I';
        if (isalpha(c) && !used[c - 'A']) {
            used[c - 'A'] = 1;
            grid[n / 5][n % 5] = c;
            n++;
        }
    }
}

void find(char c, int *r, int *col) {
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (grid[i][j] == c) { *r = i; *col = j; }
}

int prepare(char *in, char *out) {
    int n = 0;
    for (int i = 0; in[i]; i++) {
        if (!isalpha(in[i])) continue;
        char c = toupper(in[i]);
        if (c == 'J') c = 'I';
        if (n % 2 == 1 && out[n - 1] == c) out[n++] = 'X';
        out[n++] = c;
    }
    if (n % 2) out[n++] = 'X';
    out[n] = 0;
    return n;
}

void process(char *s, int n, int dir) {
    for (int i = 0; i < n; i += 2) {
        int r1, c1, r2, c2;
        find(s[i], &r1, &c1);
        find(s[i + 1], &r2, &c2);
        if (r1 == r2) {
            c1 = (c1 + dir + 5) % 5;
            c2 = (c2 + dir + 5) % 5;
        } else if (c1 == c2) {
            r1 = (r1 + dir + 5) % 5;
            r2 = (r2 + dir + 5) % 5;
        } else {
            int t = c1; c1 = c2; c2 = t;
        }
        s[i] = grid[r1][c1];
        s[i + 1] = grid[r2][c2];
    }
}

int main() {
    char key[50], text[200], buf[400];
    int choice;

    printf("Enter keyword: ");
    scanf("%49s", key);
    build(key);

    printf("Matrix:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) printf("%c ", grid[i][j]);
        printf("\n");
    }

    getchar();
    printf("Enter text: ");
    fgets(text, sizeof text, stdin);

    printf("1. Encrypt\n2. Decrypt\nChoice: ");
    scanf("%d", &choice);

    int n = prepare(text, buf);
    if (choice == 1) {
        process(buf, n, 1);
        printf("Encrypted: %s\n", buf);
    } else {
        process(buf, n, -1);
        printf("Decrypted: %s\n", buf);
    }
    return 0;
}

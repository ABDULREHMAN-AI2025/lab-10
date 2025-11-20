#include <stdio.h>
#include <string.h>

#define MAX 20
#define LEN 200

int wc(char s[]) {
    int c = 0;
    for (int i = 0; s[i]; i++)
        if ((i == 0 && s[i] != ' ') || (s[i] != ' ' && s[i-1]==' '))
            c++;
    return c;
}

int main() {
    char lv[MAX][LEN], x[LEN], t[LEN];
    int n = 0;

    FILE *f = fopen("levels.txt","r");
    if (f) {
        while (n < MAX && fgets(lv[n], LEN, f)) {
            lv[n][strcspn(lv[n], "\n")] = '\0';
            n++;
        }
        fclose(f);
    }

    while (1) {
        printf("\n1 Add\n2 Search\n3 Update\n4 Delete\n-1 Exit\nChoice: ");
        scanf(" %[^\n]", x);
        if (!strcmp(x, "-1")) break;

        if (!strcmp(x, "1") && n < MAX) {
            printf("Level: ");
            scanf(" %[^\n]", x);
            if (wc(x) <= 7) strcpy(lv[n++], x);
            else printf("Too many words.\n");
        }

        if (!strcmp(x, "2")) {
            printf("Search: ");
            scanf(" %[^\n]", t);
            for (int i = 0; i < n; i++)
                if (!strcmp(lv[i], t))
                    printf("Found at %d\n", i+1);
        }

        if (!strcmp(x, "3")) {
            printf("Update: ");
            scanf(" %[^\n]", t);
            for (int i = 0; i < n; i++)
                if (!strcmp(lv[i], t)) {
                    printf("New: ");
                    scanf(" %[^\n]", x);
                    if (wc(x) <= 7) strcpy(lv[i], x);
                    else printf("Too many words.\n");
                    break;
                }
        }

        if (!strcmp(x, "4")) {
            printf("Delete: ");
            scanf(" %[^\n]", t);
            for (int i = 0; i < n; i++)
                if (!strcmp(lv[i], t)) {
                    for (int j = i; j < n-1; j++)
                        strcpy(lv[j], lv[j+1]);
                    n--;
                    break;
                }
        }
    }

    f = fopen("levels.txt","w");
    for (int i = 0; i < n; i++) fprintf(f, "%s\n", lv[i]);
    fclose(f);

    return 0;
}


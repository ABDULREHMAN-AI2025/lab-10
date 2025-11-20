#include <stdio.h>
#include <string.h>

#define MAX 10
#define LEN 200

int main() {
    char list[MAX][LEN], x[LEN], t[LEN];
    int n = 0;

    FILE *f = fopen("playlist.txt", "r");
    if (f) {
        while (n < MAX && fgets(list[n], LEN, f)) {
            list[n][strcspn(list[n], "\n")] = '\0';
            n++;
        }
        fclose(f);
    }

    while (1) {
        printf("\n1 Add\n2 Delete\n3 Update\n4 Search\n-1 Exit\nChoice: ");
        scanf(" %[^\n]", x);
        if (!strcmp(x, "-1")) break;

        if (!strcmp(x, "1") && n < MAX) {
            printf("Title: ");
            scanf(" %[^\n]", list[n]);
            n++;
        }

        if (!strcmp(x, "2")) {
            printf("Delete: ");
            scanf(" %[^\n]", t);
            for (int i = 0; i < n; i++)
                if (!strcmp(list[i], t)) {
                    for (int j = i; j < n - 1; j++)
                        strcpy(list[j], list[j + 1]);
                    n--;
                    break;
                }
        }

        if (!strcmp(x, "3")) {
            printf("Update: ");
            scanf(" %[^\n]", t);
            for (int i = 0; i < n; i++)
                if (!strcmp(list[i], t)) {
                    printf("New: ");
                    scanf(" %[^\n]", list[i]);
                    break;
                }
        }

        if (!strcmp(x, "4")) {
            printf("Search: ");
            scanf(" %[^\n]", t);
            for (int i = 0; i < n; i++)
                if (!strcmp(list[i], t))
                    printf("Found at %d\n", i + 1);
        }
    }

    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (strcmp(list[i], list[j]) > 0) {
                strcpy(x, list[i]);
                strcpy(list[i], list[j]);
                strcpy(list[j], x);
            }

    printf("\nFinal Playlist:\n");
    for (int i = 0; i < n; i++) printf("%s\n", list[i]);

    f = fopen("playlist.txt", "w");
    for (int i = 0; i < n; i++) fprintf(f, "%s\n", list[i]);
    fclose(f);

    return 0;
}


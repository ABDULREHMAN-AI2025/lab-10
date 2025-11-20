#include <stdio.h>
#include <string.h>

#define MAX 40
#define LEN 100

int wordCount(char *s) {
    int count = 0;
    char *p = s;
    while (*p) {
        if ((*p == ' ' && p != s && *(p-1) != ' ') || (*(p+1) == '\0' && *p != ' '))
            count++;
        p++;
    }
    return count;
}

int main() {
    char affirm[MAX][LEN];
    int count = 0;
    FILE *f = fopen("affirm.txt", "r");
    if (f) {
        while (fgets(affirm[count], LEN, f) && count < MAX) {
            affirm[count][strcspn(affirm[count], "\n")] = 0;
            count++;
        }
        fclose(f);
    }

    char input[LEN];
    while (1) {
        printf("Enter command (add/search/update/delete) or -1 to exit: ");
        scanf(" %[^\n]", input);
        if (strcmp(input, "-1") == 0) break;

        if (strcmp(input, "add") == 0) {
            if (count < MAX) {
                printf("Enter affirmation (max 7 words): ");
                scanf(" %[^\n]", input);
                if (wordCount(input) <= 7) {
                    strcpy(affirm[count], input);
                    count++;
                }
            }
        } else if (strcmp(input, "search") == 0) {
            printf("Enter keyword: ");
            scanf(" %[^\n]", input);
            for (int i = 0; i < count; i++)
                if (strstr(affirm[i], input)) printf("%s\n", affirm[i]);
        } else if (strcmp(input, "update") == 0) {
            printf("Enter affirmation to update: ");
            scanf(" %[^\n]", input);
            for (int i = 0; i < count; i++) {
                if (strcmp(affirm[i], input) == 0) {
                    printf("Enter new affirmation (max 7 words): ");
                    scanf(" %[^\n]", affirm[i]);
                    if (wordCount(affirm[i]) > 7) affirm[i][0] = 0;
                    break;
                }
            }
        } else if (strcmp(input, "delete") == 0) {
            printf("Enter affirmation to delete: ");
            scanf(" %[^\n]", input);
            for (int i = 0; i < count; i++) {
                if (strcmp(affirm[i], input) == 0) {
                    for (int j = i; j < count - 1; j++)
                        strcpy(affirm[j], affirm[j + 1]);
                    count--;
                    break;
                }
            }
        }
    }

    f = fopen("affirm.txt", "w");
    for (int i = 0; i < count; i++) fprintf(f, "%s\n", affirm[i]);
    fclose(f);
}


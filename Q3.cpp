#include <stdio.h>
#include <string.h>

#define MAX 40
#define LEN 50

int main() {
    char recipes[MAX][LEN];
    int count = 0;
    FILE *f = fopen("recipes.txt", "r");
    if (f) {
        while (fgets(recipes[count], LEN, f) && count < MAX) {
            recipes[count][strcspn(recipes[count], "\n")] = 0;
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
                printf("Enter new recipe: ");
                scanf(" %[^\n]", recipes[count]);
                count++;
            }
        } else if (strcmp(input, "search") == 0) {
            printf("Enter keyword: ");
            scanf(" %[^\n]", input);
            for (int i = 0; i < count; i++)
                if (strstr(recipes[i], input)) printf("%s\n", recipes[i]);
        } else if (strcmp(input, "update") == 0) {
            printf("Enter recipe to update: ");
            scanf(" %[^\n]", input);
            for (int i = 0; i < count; i++) {
                if (strcmp(recipes[i], input) == 0) {
                    printf("Enter new name: ");
                    scanf(" %[^\n]", recipes[i]);
                    break;
                }
            }
        } else if (strcmp(input, "delete") == 0) {
            printf("Enter recipe to delete: ");
            scanf(" %[^\n]", input);
            for (int i = 0; i < count; i++) {
                if (strcmp(recipes[i], input) == 0) {
                    for (int j = i; j < count - 1; j++)
                        strcpy(recipes[j], recipes[j + 1]);
                    count--;
                    break;
                }
            }
        }
    }

    for (int i = 0; i < count - 1; i++)
        for (int j = i + 1; j < count; j++)
            if (strcmp(recipes[i], recipes[j]) > 0) {
                char temp[LEN];
                strcpy(temp, recipes[i]);
                strcpy(recipes[i], recipes[j]);
                strcpy(recipes[j], temp);
            }

    f = fopen("recipes.txt", "w");
    for (int i = 0; i < count; i++) fprintf(f, "%s\n", recipes[i]);
    fclose(f);
}


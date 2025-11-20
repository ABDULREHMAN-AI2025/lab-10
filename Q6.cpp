#include <stdio.h>
#include <string.h>

#define MAX 40
#define LEN 100

void display(char notes[][LEN], int n){
    for(int i=0;i<n;i++) printf("%s\n", notes[i]);
}

void add(char notes[][LEN], int *n, char *note){
    if(*n<MAX) strcpy(notes[(*n)++], note);
}

void update(char notes[][LEN], int n, char *old, char *newt){
    for(int i=0;i<n;i++){
        if(strcmp(notes[i], old)==0){
            strcpy(notes[i], newt);
            break;
        }
    }
}

void deleting(char notes[][LEN], int *n, char *note){
    for(int i=0;i<*n;i++){
        if(strcmp(notes[i], note)==0){
            for(int j=i;j<*n-1;j++) strcpy(notes[j], notes[j+1]);
            (*n)--;
            break;
        }
    }
}

void search(char notes[][LEN], int n, char *key){
    for(int i=0;i<n;i++){
        if(strstr(notes[i], key)) printf("%s\n", notes[i]);
    }
}

int countWord(char notes[][LEN], int n, char *word){
    int total=0;
    for(int i=0;i<n;i++){
        char *p = notes[i];
        while((p = strstr(p, word)) != NULL){
            total++;
            p += strlen(word);
        }
    }
    return total;
}

int main(){
    char notes[MAX][LEN];
    char cmd[LEN], tmp[LEN], tmp2[LEN];
    int n=0;

    FILE *f = fopen("episodes.txt", "r");
    if(f){
        while(fgets(notes[n], LEN, f) && n<MAX){
            notes[n][strcspn(notes[n], "\n")]=0;
            n++;
        }
        fclose(f);
    }

    while(1){
        printf("Command (add/search/update/deleting/count/display/-1): ");
        scanf(" %[^\n]", cmd);

        if(strcmp(cmd,"-1")==0) break;

        if(strcmp(cmd,"add")==0){
            printf("Enter note: ");
            scanf(" %[^\n]", tmp);
            add(notes, &n, tmp);
        }
        else if(strcmp(cmd,"search")==0){
            printf("Enter keyword: ");
            scanf(" %[^\n]", tmp);
            search(notes, n, tmp);
        }
        else if(strcmp(cmd,"update")==0){
            printf("Note to update: ");
            scanf(" %[^\n]", tmp);
            printf("New note: ");
            scanf(" %[^\n]", tmp2);
            update(notes, n, tmp, tmp2);
        }
        else if(strcmp(cmd,"deleting")==0){
            printf("Note to delete: ");
            scanf(" %[^\n]", tmp);
            deleting(notes, &n, tmp);
        }
        else if(strcmp(cmd,"count")==0){
            printf("Word to count: ");
            scanf(" %[^\n]", tmp);
            printf("'%s' appears %d times\n", tmp, countWord(notes, n, tmp));
        }
        else if(strcmp(cmd,"display")==0){
            display(notes, n);
        }
    }

    f = fopen("episodes.txt", "w");
    for(int i=0;i<n;i++) fprintf(f,"%s\n", notes[i]);
    fclose(f);
}


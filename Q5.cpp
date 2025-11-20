#include <stdio.h>
#include <string.h>

#define MAX 40
#define LEN 100

int wordCount(char *s){
    int c=0;
    char *p=s;
    while(*p){
        if((*p==' ' && p!=s && *(p-1)!=' ') || (*(p+1)=='\0' && *p!=' ')) c++;
        p++;
    }
    return c;
}

void add(char tags[][LEN], int *n, char *tag){
    if(*n<MAX && wordCount(tag)<=7) strcpy(tags[(*n)++], tag);
}

void update(char tags[][LEN], int n, char *old, char *newt){
    for(int i=0;i<n;i++){
        if(strcmp(tags[i], old)==0){
            if(wordCount(newt)<=7) strcpy(tags[i], newt);
            break;
        }
    }
}

void deleteTag(char tags[][LEN], int *n, char *tag){
    for(int i=0;i<*n;i++){
        if(strcmp(tags[i], tag)==0){
            for(int j=i;j<*n-1;j++) strcpy(tags[j], tags[j+1]);
            (*n)--;
            break;
        }
    }
}

void search(char tags[][LEN], int n, char *key){
    for(int i=0;i<n;i++) if(strstr(tags[i], key)) printf("%s\n", tags[i]);
}

void display(char tags[][LEN], int n){
    for(int i=0;i<n;i++) printf("%s\n", tags[i]);
}

int main(){
    char tags[MAX][LEN];
    char cmd[LEN], tmp[LEN];
    int n=0;

    FILE *f = fopen("tags.txt", "r");
    if(f){
        while(fgets(tags[n], LEN, f) && n<MAX){
            tags[n][strcspn(tags[n], "\n")] = 0;
            n++;
        }
        fclose(f);
    }

    while(1){
        printf("Enter command (add/update/delete/search/display) or -1 to exit: ");
        scanf(" %[^\n]", cmd);

        if(strcmp(cmd, "-1")==0) break;

        if(strcmp(cmd, "add")==0){
            printf("Enter new tag: ");
            scanf(" %[^\n]", tmp);
            add(tags, &n, tmp);
        }
        else if(strcmp(cmd, "update")==0){
            char newt[LEN];
            printf("Enter tag to update: ");
            scanf(" %[^\n]", tmp);
            printf("Enter new tag: ");
            scanf(" %[^\n]", newt);
            update(tags, n, tmp, newt);
        }
        else if(strcmp(cmd, "delete")==0){
            printf("Enter tag to delete: ");
            scanf(" %[^\n]", tmp);
            deleteTag(tags, &n, tmp);
        }
        else if(strcmp(cmd, "search")==0){
            printf("Enter keyword: ");
            scanf(" %[^\n]", tmp);
            search(tags, n, tmp);
        }
        else if(strcmp(cmd, "display")==0){
            display(tags, n);
        }
    }

    f = fopen("tags.txt", "w");
    for(int i=0;i<n;i++) fprintf(f, "%s\n", tags[i]);
    fclose(f);
    return 0;
}

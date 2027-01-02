#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct directory {
    char dname[30];
    char fname[10][30];
    int fcnt;
};

int main() {
    struct directory dir[10];
    int i, j, k, ch, dcnt = 0;
    char f[30], d[30];

    while (1) {
        printf("\n1. Create Directory");
        printf("\t2. Create File");
        printf("\n3. Delete File");
        printf("\t4. Search File");
        printf("\n5. Display");
        printf("\t6. Exit");
        printf("\nEnter your choice -- ");
        scanf("%d", &ch);

        switch (ch) {
        case 1:
            if (dcnt == 10) {
                printf("Directory limit reached");
                break;
            }

            printf("\nEnter name of directory -- ");
            scanf("%29s", dir[dcnt].dname);

            for (i = 0; i < dcnt; i++)
                if (strcmp(dir[dcnt].dname, dir[i].dname) == 0)
                    break;

            if (i < dcnt)
                printf("Directory already exists");
            else {
                dir[dcnt].fcnt = 0;
                dcnt++;
                printf("Directory created");
            }
            break;

        case 2:
        case 3:
        case 4:
            printf("\nEnter name of the directory -- ");
            scanf("%29s", d);

            for (i = 0; i < dcnt; i++)
                if (strcmp(d, dir[i].dname) == 0)
                    break;

            if (i == dcnt) {
                printf("Directory %s not found", d);
                break;
            }

            printf("Enter name of the file -- ");
            scanf("%29s", f);

            for (j = 0; j < dir[i].fcnt; j++)
                if (strcmp(f, dir[i].fname[j]) == 0)
                    break;

            if (ch == 2) {
                if (j < dir[i].fcnt)
                    printf("File already exists");
                else if (dir[i].fcnt == 10)
                    printf("Directory Full");
                else {
                    strcpy(dir[i].fname[dir[i].fcnt], f);
                    dir[i].fcnt++;
                    printf("File created");
                }
            }

            else if (ch == 3) {
                if (j == dir[i].fcnt)
                    printf("File %s not found", f);
                else {
                    printf("File %s is deleted", f);

                    for (k = j; k < dir[i].fcnt - 1; k++)
                        strcpy(dir[i].fname[k],
                               dir[i].fname[k + 1]);

                    dir[i].fcnt--;
                }
            }

            else {
                if (j < dir[i].fcnt)
                    printf("File %s is found", f);
                else
                    printf("File %s not found", f);
            }
            break;

        case 5:
            if (dcnt == 0)
                printf("\nNo Directory");
            else {
                printf("\nDirectory\tFiles\n");

                for (i = 0; i < dcnt; i++) {
                    printf("%s\t\t", dir[i].dname);

                    for (j = 0; j < dir[i].fcnt; j++)
                        printf("%s ", dir[i].fname[j]);

                    printf("\n");
                }
            }
            break;

        case 6:
            exit(0);

        default:
            printf("Invalid choice");
        }
    }

    return 0;
}

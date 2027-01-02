#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct directory {
    char dname[30];
    char fname[10][30];
    int fcnt;
};

int main() {
    struct directory dir;
    int i, j, ch;
    char f[30];

    dir.fcnt = 0;

    printf("\nEnter name of directory -- ");
    scanf("%29s", dir.dname);

    while (1) {
        printf("\n1. Create File");
        printf("\t2. Delete File");
        printf("\n3. Search File");
        printf("\t4. Display Files");
        printf("\t5. Exit");
        printf("\nEnter your choice -- ");
        scanf("%d", &ch);

        switch (ch) {
        case 1:
            if (dir.fcnt == 10) {
                printf("Directory Full");
                break;
            }

            printf("\nEnter the name of the file -- ");
            scanf("%29s", f);

            for (i = 0; i < dir.fcnt; i++)
                if (strcmp(f, dir.fname[i]) == 0)
                    break;

            if (i < dir.fcnt)
                printf("File already exists");
            else {
                strcpy(dir.fname[dir.fcnt], f);
                dir.fcnt++;
                printf("File created");
            }
            break;

        case 2:
            printf("\nEnter the name of the file -- ");
            scanf("%29s", f);

            for (i = 0; i < dir.fcnt; i++)
                if (strcmp(f, dir.fname[i]) == 0)
                    break;

            if (i == dir.fcnt)
                printf("File %s not found", f);
            else {
                printf("File %s is deleted", f);

                for (j = i; j < dir.fcnt - 1; j++)
                    strcpy(dir.fname[j], dir.fname[j + 1]);

                dir.fcnt--;
            }
            break;

        case 3:
            printf("\nEnter the name of the file -- ");
            scanf("%29s", f);

            for (i = 0; i < dir.fcnt; i++)
                if (strcmp(f, dir.fname[i]) == 0)
                    break;

            if (i < dir.fcnt)
                printf("File %s is found", f);
            else
                printf("File %s not found", f);
            break;

        case 4:
            if (dir.fcnt == 0)
                printf("\nDirectory Empty");
            else {
                printf("\nThe Files are -- ");
                for (i = 0; i < dir.fcnt; i++)
                    printf("\t%s", dir.fname[i]);
            }
            break;

        case 5:
            exit(0);

        default:
            printf("Invalid choice");
        }
    }

    return 0;
}

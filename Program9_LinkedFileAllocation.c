#include <stdio.h>

#define MAX 50

int main()
{
    int f[MAX] = {0};
    int next[MAX];
    int p, st, len, i, j, count;
    char c;

    for(i = 0; i < MAX; i++)
        next[i] = -1;

    printf("Enter how many blocks already allocated: ");
    scanf("%d", &p);

    printf("Enter blocks already allocated: ");

    for(i = 0; i < p; i++)
    {
        scanf("%d", &j);

        if(j < 0 || j >= MAX || f[j] == 1)
        {
            printf("Invalid block");
            return 0;
        }

        f[j] = 1;
    }

    do
    {
        printf("\nEnter index starting block and length: ");
        scanf("%d%d", &st, &len);

        if(st < 0 || st >= MAX || len <= 0 || len > MAX)
        {
            printf("Invalid input");
        }
        else if(f[st] == 1)
        {
            printf("%d starting block is already allocated\n", st);
        }
        else
        {
            count = 1;
            f[st] = 1;
            i = st;

            while(count < len)
            {
                for(j = 0; j < MAX; j++)
                {
                    int b = (st + 1 + j) % MAX;

                    if(f[b] == 0)
                    {
                        next[i] = b;
                        f[b] = 1;
                        i = b;
                        count++;
                        break;
                    }
                }
            }

            printf("\nLinked File Allocation:\n");

            i = st;

            while(i != -1)
            {
                printf("%d", i);
                i = next[i];

                if(i != -1)
                    printf(" ---> ");
            }

            printf(" ---> NULL\n");
        }

        printf("\nDo you want to enter more file (Yes-1/No-0): ");
        scanf(" %c", &c);

    } while(c == '1');

    return 0;
}

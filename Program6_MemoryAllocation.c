#include <stdio.h>

void allocate(int blocks[], int nb, int process[], int np, int type)
{
    int temp[20], allocated[20];

    for (int i = 0; i < nb; i++)
        temp[i] = blocks[i];

    for (int i = 0; i < np; i++)
    {
        allocated[i] = -1;
        int index = -1;

        for (int j = 0; j < nb; j++)
        {
            if (temp[j] >= process[i])
            {
                if (type == 1)
                {
                    index = j;
                    break;
                }
                if (type == 2 &&
                    (index == -1 || temp[j] < temp[index]))
                    index = j;

                if (type == 3 &&
                    (index == -1 || temp[j] > temp[index]))
                    index = j;
            }
        }

        if (index != -1)
        {
            allocated[i] = index;
            temp[index] -= process[i];
        }
    }

    printf("\nAllocation Result:\n");
    printf("Process\tSize\tBlock\n");

    for (int i = 0; i < np; i++)
    {
        printf("P%d\t%d\t", i + 1, process[i]);

        if (allocated[i] == -1)
            printf("Not Allocated\n");
        else
            printf("%d\n", allocated[i] + 1);
    }
}

int main()
{
    int blocks[20], process[20];
    int nb, np;

    printf("Enter number of memory blocks: ");
    scanf("%d", &nb);

    printf("Enter block sizes:\n");
    for (int i = 0; i < nb; i++)
        scanf("%d", &blocks[i]);

    printf("Enter number of processes: ");
    scanf("%d", &np);

    printf("Enter process sizes:\n");
    for (int i = 0; i < np; i++)
        scanf("%d", &process[i]);

    printf("\n--- FIRST FIT ---\n");
    allocate(blocks, nb, process, np, 1);

    printf("\n--- BEST FIT ---\n");
    allocate(blocks, nb, process, np, 2);

    printf("\n--- WORST FIT ---\n");
    allocate(blocks, nb, process, np, 3);

    return 0;
}

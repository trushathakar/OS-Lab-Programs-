#include <stdio.h>

int main()
{
    int pages[50], frames[10], last[10];
    int n, f, faults, hits, i, j, k, found;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter page reference string:\n");
    for (i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &f);

    // FIFO
    for (i = 0; i < f; i++)
        frames[i] = -1;

    faults = 0;
    hits = 0;
    k = 0;

    for (i = 0; i < n; i++)
    {
        found = 0;

        for (j = 0; j < f; j++)
            if (frames[j] == pages[i])
                found = 1;

        if (found)
            hits++;
        else
        {
            frames[k] = pages[i];
            k = (k + 1) % f;
            faults++;
        }
    }

    printf("\nFIFO Page Faults = %d", faults);
    printf("\nFIFO Page Hits = %d\n", hits);

    // LRU
    for (i = 0; i < f; i++)
    {
        frames[i] = -1;
        last[i] = -1;
    }

    faults = 0;
    hits = 0;

    for (i = 0; i < n; i++)
    {
        found = -1;

        for (j = 0; j < f; j++)
            if (frames[j] == pages[i])
                found = j;

        if (found != -1)
        {
            hits++;
            last[found] = i;
        }
        else
        {
            k = 0;

            for (j = 0; j < f; j++)
                if (frames[j] == -1)
                {
                    k = j;
                    break;
                }
                else if (last[j] < last[k])
                    k = j;

            frames[k] = pages[i];
            last[k] = i;
            faults++;
        }
    }

    printf("\nLRU Page Faults = %d", faults);
    printf("\nLRU Page Hits = %d\n", hits);

    return 0;
}


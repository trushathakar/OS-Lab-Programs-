#include <stdio.h>

int main() {
    int n, b[20], r[20], w[20], t[20], p[20];
    int i, j, c, q, time = 0, temp;
    float aw = 0, at = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    if (n < 1 || n > 20) return 1;

    printf("Enter burst times: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &b[i]);
        if (b[i] <= 0) return 1;
        r[i] = b[i];
        p[i] = i + 1;
    }

    printf("1.FCFS  2.SJF  3.Round Robin\n");
    printf("Enter choice: ");
    scanf("%d", &c);

    if (c == 2) {
        for (i = 0; i < n-1; i++)
            for (j = i+1; j < n; j++)
                if (b[i] > b[j]) {
                    temp=b[i]; b[i]=b[j]; b[j]=temp;
                    temp=p[i]; p[i]=p[j]; p[j]=temp;
                }
    }

    if (c == 1 || c == 2) {
        for (i = 0; i < n; i++) {
            w[i] = time;
            time += b[i];
            t[i] = time;
        }
    }
    else if (c == 3) {
        printf("Enter time quantum: ");
        scanf("%d", &q);
        if (q <= 0) return 1;

        int done;
        do {
            done = 1;
            for (i = 0; i < n; i++) {
                if (r[i] > 0) {
                    done = 0;
                    if (r[i] > q) {
                        time += q;
                        r[i] -= q;
                    } else {
                        time += r[i];
                        r[i] = 0;
                        t[i] = time;
                        w[i] = t[i] - b[i];
                    }
                }
            }
        } while (!done);
    } else return 1;

    printf("\nProcess\tBT\tWT\tTAT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n",
               p[i], b[i], w[i], t[i]);
        aw += w[i];
        at += t[i];
    }

    printf("Average WT = %.2f\n", aw/n);
    printf("Average TAT = %.2f\n", at/n);
    return 0;
}

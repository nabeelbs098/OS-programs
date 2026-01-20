#include <stdio.h>

int front = -1, rear = -1;

void push(int q[], int x, int n)
{
    if (front == -1)
    {
        front = rear = 0;
        q[rear] = x;
    }
    else
    {
        rear = (rear + 1) % n;
        q[rear] = x;
    }
}

int pop(int q[], int n)
{
    if (front == -1)
        return -1;

    int c = q[front];

    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % n;

    return c;
}

struct process
{
    int pid, at, bt, ct, tat, wt;
};

int main()
{
    int n, i, j, k, tq;
    printf("Enter the number of process: ");
    scanf("%d", &n);

    int q[n], b[n];
    struct process p[n], temp;

    for (i = 0; i < n; i++)
    {
        p[i].pid = i;
        printf("Enter arrival time of p%d: ", i + 1);
        scanf("%d", &p[i].at);
        printf("Enter burst time of p%d: ", i + 1);
        scanf("%d", &p[i].bt);
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    /* Sort by arrival time */
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (p[j].at > p[j + 1].at)
            {
                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }

    for (i = 0; i < n; i++)
        b[i] = p[i].bt;

    int c_time = 0;
    double t_waiting = 0, t_tat = 0;

    push(q, p[0].pid, n);
    i = 1;
    k = pop(q, n);

    while (k != -1)
    {
        if (b[k] > tq)
        {
            c_time += tq;
            b[k] -= tq;

            while (i < n && p[i].at <= c_time)
            {
                push(q, p[i].pid, n);
                i++;
            }
            push(q, k, n);
        }
        else
        {
            c_time += b[k];
            b[k] = 0;

            p[k].ct = c_time;
            p[k].tat = p[k].ct - p[k].at;
            p[k].wt = p[k].tat - p[k].bt;

            t_waiting += p[k].wt;
            t_tat += p[k].tat;

            while (i < n && p[i].at <= c_time)
            {
                push(q, p[i].pid, n);
                i++;
            }
        }
        k = pop(q, n);
    }

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++)
        printf("p%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);

    printf("Total waiting time = %.2lf\n", t_waiting);
    printf("Average waiting time = %.2lf\n", t_waiting / n);
    printf("Total Turnaround time = %.2lf\n", t_tat);
    printf("Average Turnaround time = %.2lf\n", t_tat / n);

    return 0;
}

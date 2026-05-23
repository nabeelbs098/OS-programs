#include<stdio.h>
struct process
{
    int pid,at,bt,ct,tat,wt;
};
void main()
{
    int n,i,j;
    printf("Enter the number of process: ");
    scanf("%d",&n);
    struct process p[n],temp;
    for(int i=0;i<n;i++)
    {
        p[i].pid=i+1;
        printf("Enter arrival time of p%d: ",i+1);
        scanf("%d",&p[i].at);
        printf("Enter burst time of p%d: ",i+1);
        scanf("%d",&p[i].bt);
    }
    for(i=0;i<n-1;i++)
    {
        for(j=0;j<n-i-1;j++)
        {
            if(p[j].at>p[j+1].at)
            {
                struct process temp=p[j];
                p[j]=p[j+1];
                p[j+1]=temp;
            }
        }
    }
    int c_time=p[0].at;
    for(i=0;i<n;i++)
    {
        if(c_time < p[i].at)
            c_time = p[i].at;
        c_time += p[i].bt;
        p[i].ct = c_time;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
    }
    double t_waiting=0,t_tat=0;
    for(i=0;i<n;i++)   
    {
        t_waiting += p[i].wt;
        t_tat += p[i].tat;
    }
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for(i=0;i<n;i++)    {
        printf("p%d\t%d\t%d\t%d\t%d\t%d\n",p[i].pid,p[i].at,p[i].bt,p[i].ct,p[i].tat,p[i].wt);
    }
    printf("\nAverage Waiting Time: %.2f\n",t_waiting/n);
    printf("Average Turnaround Time: %.2f\n",t_tat/n);
}
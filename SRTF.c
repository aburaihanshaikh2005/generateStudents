#include <stdio.h>

int main()
{ int n, i, time = 0, completed = 0; 
int at[20], bt[20], rt[20]; 
int ct[20], tat[20], wt[20]; 
int shortest, min_rt; float avg_wt = 0, avg_tat = 0;

printf("Enter number of processes: ");
scanf("%d", &n);

for(i = 0; i < n; i++)
{
    printf("\nEnter Arrival Time of P%d: ", i+1);
    scanf("%d", &at[i]);

    printf("Enter Burst Time of P%d: ", i+1);
    scanf("%d", &bt[i]);

    rt[i] = bt[i];
}

while(completed != n)
{
    shortest = -1;
    min_rt = 999999;

    for(i = 0; i < n; i++)
    {
        if(at[i] <= time && rt[i] > 0 &&
           rt[i] < min_rt)
        {
            min_rt = rt[i];
            shortest = i;
        }
    }

    if(shortest == -1)
    {
        time++;
        continue;
    }

    rt[shortest]--;
    time++;

    if(rt[shortest] == 0)
    {
        completed++;

        ct[shortest] = time;
        tat[shortest] = ct[shortest] - at[shortest];
        wt[shortest] = tat[shortest] - bt[shortest];
    }
}

printf("\n\n========== SRTF SCHEDULING TABLE ==========\n");

printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");

for(i = 0; i < n; i++)
{
    printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
    i+1, at[i], bt[i], ct[i], tat[i], wt[i]);

    avg_wt += wt[i];
    avg_tat += tat[i];
}

printf("\nAverage Waiting Time = %.2f", avg_wt/n);
printf("\nAverage Turnaround Time = %.2f\n", avg_tat/n);

return 0;


}

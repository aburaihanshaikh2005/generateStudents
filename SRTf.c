#include <stdio.h>

int main() 
{ int n, i, time = 0, completed = 0; 
int at[20], bt[20], rt[20];
int ct[20], tat[20], wt[20], response[20]; 
int shortest, min_rt; int first[20] = {0};

float avg_wt = 0, avg_tat = 0, avg_rt = 0;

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

    if(first[shortest] == 0)
    {
        response[shortest] = time - at[shortest];
        first[shortest] = 1;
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

printf("\nPID\tAT\tBT\tCT\tTAT\tWT\tRT\n");

for(i = 0; i < n; i++)
{
    printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
    i+1, at[i], bt[i], ct[i],
    tat[i], wt[i], response[i]);

    avg_wt += wt[i];
    avg_tat += tat[i];
    avg_rt += response[i];
}

printf("\nAverage Waiting Time = %.2f", avg_wt/n);
printf("\nAverage Turnaround Time = %.2f", avg_tat/n);
printf("\nAverage Response Time = %.2f\n", avg_rt/n);

return 0;


}

### Exp-3
## Simulation on cpu scheduling  algorithms 

```bash
#include <stdio.h>

struct process
{
    int pid, bt, at, priority;
    int wt, tat, ct, rt;
};

void display(struct process p[], int n)
{
    int i;
    float avgwt = 0, avgtat = 0;

    printf("\nPID\tBT\tAT\tWT\tTAT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\n",
        p[i].pid, p[i].bt, p[i].at,
        p[i].wt, p[i].tat);

        avgwt += p[i].wt;
        avgtat += p[i].tat;
    }

    printf("\nAverage Waiting Time = %.2f", avgwt/n);
    printf("\nAverage Turnaround Time = %.2f\n", avgtat/n);
}

void fcfs(struct process p[], int n)
{
    int i, time = 0;

    for(i = 0; i < n; i++)
    {
        if(time < p[i].at)
            time = p[i].at;

        time += p[i].bt;
        p[i].ct = time;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
    }

    display(p, n);
}

void sjf(struct process p[], int n)
{
    int i, j;
    struct process temp;

    for(i = 0; i < n-1; i++)
    {
        for(j = i+1; j < n; j++)
        {
            if(p[i].bt > p[j].bt)
            {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    fcfs(p, n);
}

void priority(struct process p[], int n)
{
    int i, j;
    struct process temp;

    for(i = 0; i < n-1; i++)
    {
        for(j = i+1; j < n; j++)
        {
            if(p[i].priority > p[j].priority)
            {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    fcfs(p, n);
}

void roundrobin(struct process p[], int n, int q)
{
    int i, time = 0, done;

    for(i = 0; i < n; i++)
        p[i].rt = p[i].bt;

    do
    {
        done = 1;

        for(i = 0; i < n; i++)
        {
            if(p[i].rt > 0)
            {
                done = 0;

                if(p[i].rt > q)
                {
                    time += q;
                    p[i].rt -= q;
                }
                else
                {
                    time += p[i].rt;
                    p[i].rt = 0;
                    p[i].ct = time;
                    p[i].tat = p[i].ct - p[i].at;
                    p[i].wt = p[i].tat - p[i].bt;
                }
            }
        }
    } while(!done);

    display(p, n);
}

int main()
{
    struct process p[20];
    int n, i, choice, q;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        p[i].pid = i+1;

        printf("Enter Burst Time, Arrival Time and Priority for P%d: ", i+1);
        scanf("%d%d%d", &p[i].bt, &p[i].at, &p[i].priority);
    }

    do
    {
        printf("\n1. FCFS");
        printf("\n2. SJF");
        printf("\n3. Priority Scheduling");
        printf("\n4. Round Robin");
        printf("\n5. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("\nFCFS Scheduling\n");
                fcfs(p, n);
                break;

            case 2:
                printf("\nSJF Scheduling\n");
                sjf(p, n);
                break;

            case 3:
                printf("\nPriority Scheduling\n");
                priority(p, n);
                break;

            case 4:
                printf("\nEnter Time Quantum: ");
                scanf("%d", &q);
                roundrobin(p, n, q);
                break;

            case 5:
                printf("\nExiting Program\n");
                break;

            default:
                printf("\nInvalid Choice\n");
        }

    } while(choice != 5);

    return 0;
}
```
![fcfsOutput](images/fcfs.png)
![SjfOutput](images/sjf.png)
![Priority.Output](images/ps.png)
![RROutput](images/rr.png)
![Output](images/exitt.png)
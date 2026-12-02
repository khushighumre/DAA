
#include <stdio.h>

struct Job
{
    int id;
    int deadline;
    int profit;
};

int main()
{
    int n;
    struct Job job[100], temp;
    int slot[101] = {0};
    int totalProfit = 0;

    printf("Enter number of jobs: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++)
    {
        job[i].id = i + 1;

        printf("Enter deadline and profit for Job %d: ", i + 1);
        scanf("%d %d", &job[i].deadline, &job[i].profit);
    }

    // Sort jobs by profit in descending order
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            if(job[i].profit < job[j].profit)
            {
                temp = job[i];
                job[i] = job[j];
                job[j] = temp;
            }
        }
    }

    // Schedule jobs
    for(int i = 0; i < n; i++)
    {
        for(int j = job[i].deadline; j >= 1; j--)
        {
            if(slot[j] == 0)
            {
                slot[j] = job[i].id;
                totalProfit += job[i].profit;
                break;
            }
        }
    }

    printf("\nScheduled jobs:\n");

    for(int i = 1; i <= n; i++)
    {
        if(slot[i] != 0)
            printf("Job %d in Slot %d\n", slot[i], i);
    }

    printf("Maximum Profit: %d\n", totalProfit);

    return 0;
}

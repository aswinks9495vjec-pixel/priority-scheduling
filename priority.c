#include <stdio.h>
#include <string.h>

struct Process {
    char pid[10];
    int at, bt, pr;
    int wt, tat, completed;
};

int main() {
    int n, i, completed = 0, time = 0;
    float total_wt = 0, total_tat = 0;

    printf("Enter number of processes:\n");
    scanf("%d", &n);

    struct Process p[n];

    printf("Enter PID AT BT PR:\n");
    for (i = 0; i < n; i++) {
        scanf("%s %d %d %d", p[i].pid, &p[i].at, &p[i].bt, &p[i].pr);
        p[i].completed = 0;
    }

    while (completed < n) {
        int idx = -1;
        int max_pr = -1;

        // Find highest priority process among arrived ones
        for (i = 0; i < n; i++) {
            if (p[i].at <= time && p[i].completed == 0) {
                if (p[i].pr > max_pr) {
                    max_pr = p[i].pr;
                    idx = i;
                }
                // Tie breaker: earlier arrival time
                else if (p[i].pr == max_pr) {
                    if (p[i].at < p[idx].at) {
                        idx = i;
                    }
                }
            }
        }

        // If no process is ready
        if (idx == -1) {
            time++;
        } else {
            // Execute process
            p[idx].wt = time - p[idx].at;
            time += p[idx].bt;
            p[idx].tat = p[idx].wt + p[idx].bt;

            total_wt += p[idx].wt;
            total_tat += p[idx].tat;

            p[idx].completed = 1;
            completed++;
        }
    }

    printf("\nWaiting Time:\n");
    for (i = 0; i < n; i++) {
        printf("%s %d\n", p[i].pid, p[i].wt);
    }

    printf("Turnaround Time:\n");
    for (i = 0; i < n; i++) {
        printf("%s %d\n", p[i].pid, p[i].tat);
    }

    printf("Average Waiting Time: %.2f\n", total_wt / n);
    printf("Average Turnaround Time: %.2f\n", total_tat / n);

    return 0;
}

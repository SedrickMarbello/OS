#include <stdio.h>
struct process { int pid, bt, remaining, ct, tat, wt; };

int main() {
    int n, tq, i, completed=0, current_time=0;
    float total_wt=0, total_tat=0;
    printf("Enter number of processes: "); scanf("%d", &n);
    struct process p[n];
    for(i=0; i<n; i++) {
        printf("Enter Burst Time for Process %d: ", i+1);
        scanf("%d", &p[i].bt);
        p[i].remaining=p[i].bt; p[i].pid=i+1;
    }
    printf("Enter Time Quantum: "); scanf("%d", &tq);

    while(completed < n) {
        for(i=0; i<n; i++) {
            if(p[i].remaining > 0) {
                if(p[i].remaining > tq) {
                    current_time += tq;
                    p[i].remaining -= tq;
                } else {
                    current_time += p[i].remaining;
                    p[i].ct = current_time;
                    p[i].remaining = 0;
                    completed++;
                }
            }
        }
    }
    for(i=0; i<n; i++) {
        p[i].tat = p[i].ct; // AT = 0, so TAT = CT - 0 = CT
        p[i].wt  = p[i].tat - p[i].bt;
        total_wt += p[i].wt; total_tat += p[i].tat;
    }
    printf("\nP\tBT\tCT\tTAT\tWT\n");
    for(i=0; i<n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    printf("\nAverage Waiting Time = %.2f\nAverage Turnaround Time = %.2f\n", total_wt/n, total_tat/n);
    return 0;
}
// Compile: gcc rr.c -o rr
// Run: ./rr

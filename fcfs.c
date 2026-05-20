#include <stdio.h>
struct process { int pid, at, bt, ct, tat, wt; };

int main() {
    int n, i, j; float total_wt=0, total_tat=0;
    printf("Enter number of processes: "); scanf("%d", &n);
    struct process p[n], temp;

    for(i=0; i<n; i++) {
        printf("\nEnter Arrival Time and Burst Time for Process %d: ", i+1);
        scanf("%d %d", &p[i].at, &p[i].bt);
        p[i].pid = i + 1;
    }
    // Sort by Arrival Time
    for(i=0; i<n-1; i++)
        for(j=i+1; j<n; j++)
            if(p[i].at > p[j].at) { temp=p[i]; p[i]=p[j]; p[j]=temp; }

    // Completion Time
    p[0].ct = p[0].at + p[0].bt;
    for(i=1; i<n; i++) {
        if(p[i].at > p[i-1].ct) p[i].ct = p[i].at + p[i].bt; // CPU idle
        else p[i].ct = p[i-1].ct + p[i].bt;
    }
    for(i=0; i<n; i++) {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt  = p[i].tat - p[i].bt;
        total_wt += p[i].wt; total_tat += p[i].tat;
    }
    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");
    for(i=0; i<n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    printf("\nAverage Waiting Time = %.2f", total_wt/n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat/n);
    return 0;
}
// Compile: gcc fcfs.c -o fcfs
// Run: ./fcfs

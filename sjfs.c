#include <stdio.h>
struct process { int pid, at, bt, ct, tat, wt, completed; };

int main() {
    int n, i, count=0; float total_wt=0, total_tat=0;
    int current_time=0;
    printf("Enter number of processes: "); scanf("%d", &n);
    struct process p[n];
    for(i=0; i<n; i++) {
        printf("Enter Arrival Time and Burst Time for Process %d: ", i+1);
        scanf("%d %d", &p[i].at, &p[i].bt);
        p[i].pid=i+1; p[i].completed=0;
    }
    while(count < n) {
        int idx=-1, min_bt=100000;
        for(i=0; i<n; i++)
            if(p[i].at <= current_time && p[i].completed==0)
                if(p[i].bt < min_bt) { min_bt=p[i].bt; idx=i; }
        if(idx != -1) {
            current_time += p[idx].bt;
            p[idx].ct = current_time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt  = p[idx].tat - p[idx].bt;
            total_wt += p[idx].wt; total_tat += p[idx].tat;
            p[idx].completed=1; count++;
        } else current_time++; // No process arrived yet
    }
    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");
    for(i=0; i<n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    printf("\nAverage Waiting Time = %.2f\nAverage Turnaround Time = %.2f\n", total_wt/n, total_tat/n);
    return 0;
}
// Compile: gcc sjfs.c -o sjfs
// Run: ./sjfs

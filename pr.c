#include <stdio.h>
struct Process { int pid, at, bt, pr, ct, tat, wt, done; };

int main() {
    int n; printf("Enter number of processes: "); scanf("%d",&n);
    struct Process p[n];
    for(int i=0;i<n;i++) {
        p[i].pid=i+1; p[i].done=0;
        printf("\nProcess %d\nArrival Time: ",i+1); scanf("%d",&p[i].at);
        printf("Burst Time: "); scanf("%d",&p[i].bt);
        printf("Priority: "); scanf("%d",&p[i].pr);
    }
    int completed=0, time=0; float total_wt=0, total_tat=0;
    while(completed < n) {
        int idx=-1, maxPriority=-1;
        for(int i=0;i<n;i++)
            if(p[i].at <= time && p[i].done==0)
                if(p[i].pr > maxPriority) { maxPriority=p[i].pr; idx=i; }
        if(idx != -1) {
            time += p[idx].bt; p[idx].ct=time;
            p[idx].tat=p[idx].ct-p[idx].at; p[idx].wt=p[idx].tat-p[idx].bt;
            total_tat+=p[idx].tat; total_wt+=p[idx].wt;
            p[idx].done=1; completed++;
        } else time++;
    }
    printf("\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n");
    for(int i=0;i<n;i++)
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n",p[i].pid,p[i].at,p[i].bt,p[i].pr,p[i].ct,p[i].tat,p[i].wt);
    printf("\nAverage Turnaround Time = %.2f\nAverage Waiting Time = %.2f\n", total_tat/n, total_wt/n);
    return 0;
}
// Compile: gcc pr.c -o pr
// Run: ./pr

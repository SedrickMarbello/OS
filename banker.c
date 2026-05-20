#include <stdio.h>

int main() {
    int n = 5, m = 3;
    int alloc[5][3] = { {0,1,0},{2,0,0},{3,0,2},{2,1,1},{0,0,2} };
    int max[5][3]   = { {7,5,3},{3,2,2},{9,0,2},{2,2,2},{4,3,3} };
    int avail[3]    = { 3,3,2 };

    int need[5][3], finish[5]={0}, safeSeq[5], work[3];
    int count=0;

    for(int i=0; i<m; i++) work[i] = avail[i]; // Work = Available

    for(int i=0; i<n; i++)
        for(int j=0; j<m; j++)
            need[i][j] = max[i][j] - alloc[i][j]; // Need = Max - Alloc

    while(count < n) {
        int found=0;
        for(int i=0; i<n; i++) {
            if(!finish[i]) {
                int j;
                for(j=0; j<m; j++)
                    if(need[i][j] > work[j]) break; // Can't run this process
                if(j == m) { // All needs satisfied (need <= work)
                    for(int k=0; k<m; k++) work[k] += alloc[i][k]; // Simulate release
                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }
        if(!found) { printf("System is in UNSAFE state\n"); return 0; }
    }
    printf("System is in SAFE state\nSafe sequence: ");
    for(int i=0; i<n; i++) printf("P%d ", safeSeq[i]);
    printf("\n");
    return 0;
}
// Compile: gcc banker.c -o banker
// Run: ./banker
// Expected Output: System is in SAFE state → P1 P3 P4 P0 P2

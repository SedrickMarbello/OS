#include <stdio.h>

int main() {
    int pages[50], frames[10];
    int n, f, i, j;
    int next=0, found, faults=0;

    printf("Enter number of pages: "); scanf("%d", &n);
    printf("Enter page reference string:\n");
    for(i=0; i<n; i++) scanf("%d", &pages[i]);
    printf("Enter number of frames: "); scanf("%d", &f);

    for(i=0; i<f; i++) frames[i]=-1; // Initialize empty

    printf("\nPage\t");
    for(i=0; i<f; i++) printf("Frame%d\t", i+1);
    printf("Status\n");

    for(i=0; i<n; i++) {
        found=0;
        for(j=0; j<f; j++)
            if(frames[j]==pages[i]) { found=1; break; } // HIT

        if(!found) {
            frames[next]=pages[i];          // Replace oldest
            next=(next+1)%f;               // Advance pointer (circular)
            faults++;
        }
        printf("%d\t", pages[i]);
        for(j=0; j<f; j++)
            if(frames[j]==-1) printf("-\t"); else printf("%d\t", frames[j]);
        printf("%s\n", found ? "Hit" : "Fault");
    }
    printf("\nTotal Page Faults = %d\n", faults);
    return 0;
}
// Compile: gcc fifo.c -o fifo
// Run: ./fifo
// Enter: 8 pages → 7 0 1 2 0 3 0 4 → 3 frames

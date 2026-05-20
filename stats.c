#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

int arr[100], n;
double mean_val, median_val, stddev_val; // Global variables

int cmp(const void *a, const void *b) { return (*(int*)a - *(int*)b); }

void* calc_mean(void *arg) {
    double sum = 0;
    for(int i=0; i<n; i++) sum += arr[i];
    mean_val = sum / n;
    return NULL;
}

void* calc_median(void *arg) {
    int sorted[100];
    for(int i=0; i<n; i++) sorted[i] = arr[i];
    qsort(sorted, n, sizeof(int), cmp);
    median_val = (n%2==0) ? (sorted[n/2-1]+sorted[n/2])/2.0 : sorted[n/2];
    return NULL;
}

void* calc_stddev(void *arg) {
    double sum = 0;
    for(int i=0; i<n; i++) sum += (arr[i]-mean_val)*(arr[i]-mean_val);
    stddev_val = sqrt(sum/n);
    return NULL;
}

int main(int argc, char *argv[]) {
    n = argc - 1;
    for(int i=0; i<n; i++) arr[i] = atoi(argv[i+1]);

    pthread_t t1, t2, t3;

    pthread_create(&t1, NULL, calc_mean, NULL);
    pthread_join(t1, NULL);   // MUST join mean first (stddev needs it)

    pthread_create(&t2, NULL, calc_median, NULL);
    pthread_create(&t3, NULL, calc_stddev, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("Mean: %.2f\nMedian: %.2f\nStd Dev: %.2f\n", mean_val, median_val, stddev_val);
    return 0;
}
// Compile: gcc stats.c -o stats -lpthread -lm
// Run: ./stats 5 10 15 20 25

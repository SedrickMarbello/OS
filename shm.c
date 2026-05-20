#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

int main() {
    int shmid = shmget(IPC_PRIVATE, 1024, 0666|IPC_CREAT);
    char *shm = (char*)shmat(shmid, NULL, 0);

    if(fork() == 0) {
        // Child (P2): concatenate 3 strings with spaces
        char result[300] = "";
        char *ptr = shm + 1; // shm[0] is used as flag
        for(int i = 0; i < 3; i++) {
            if(i > 0) strcat(result, " ");
            strcat(result, ptr);
            ptr += strlen(ptr) + 1;
        }
        strcpy(shm + 200, result); // Write result at offset 200
        shm[0] = 2;               // Signal done
    } else {
        // Parent (P1): write 3 strings
        char *strings[3] = {"Hello", "S4", "Students"};
        char *ptr = shm + 1;
        for(int i = 0; i < 3; i++) {
            strcpy(ptr, strings[i]);
            ptr += strlen(strings[i]) + 1;
        }
        wait(NULL); // Wait for child to finish
        char *result = shm + 200;
        // Flip the case
        for(int i = 0; result[i]; i++)
            result[i] = isupper(result[i]) ? tolower(result[i]) : toupper(result[i]);
        printf("Flipped: %s\n", result); // Output: hELLO s4 sTUDENTS
        shmdt(shm);
        shmctl(shmid, IPC_RMID, NULL);
    }
    return 0;
}
// Compile: gcc shm.c -o shm
// Run: ./shm

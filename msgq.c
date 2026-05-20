#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msg_buf {
    long type;
    char text[100];
};

int main() {
    int mqid = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);
    struct msg_buf msg;

    if(fork() == 0) {
        // Child (Process 2): receive, reverse, send back
        msgrcv(mqid, &msg, sizeof(msg.text), 1, 0);
        int n = strlen(msg.text);
        for(int i = 0; i < n/2; i++) {
            char t = msg.text[i];
            msg.text[i] = msg.text[n-1-i];
            msg.text[n-1-i] = t;
        }
        msg.type = 2;
        msgsnd(mqid, &msg, sizeof(msg.text), 0);
    } else {
        // Parent (Process 1): send, wait, compare
        msg.type = 1;
        strcpy(msg.text, "madam");
        char orig[100];
        strcpy(orig, msg.text);
        msgsnd(mqid, &msg, sizeof(msg.text), 0);

        struct msg_buf recv;
        msgrcv(mqid, &recv, sizeof(recv.text), 2, 0);
        printf("%s is %s\n", orig, strcmp(orig, recv.text)==0 ? "palindrome" : "not palindrome");
        msgctl(mqid, IPC_RMID, NULL); // Delete queue
    }
    return 0;
}
// Compile: gcc msgq.c -o msgq
// Run: ./msgq

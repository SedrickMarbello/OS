=========================================
  KTU S4 OS Lab — All Programs
  PCCSL407 | 2024 Scheme
=========================================

HOW TO COMPILE AND RUN
-----------------------

1. rw.c         — Readers-Writers (Writer Priority)
   gcc rw.c -o rw -lpthread
   ./rw

2. pipe.c       — IPC: Pipe (sqrt b²-4ac)
   gcc pipe.c -o pipe -lm
   ./pipe

3. msgq.c       — IPC: Message Queue (Palindrome)
   gcc msgq.c -o msgq
   ./msgq

4. shm.c        — IPC: Shared Memory (Flip Case)
   gcc shm.c -o shm
   ./shm

5. stats.c      — Threads: Mean, Median, Std Dev
   gcc stats.c -o stats -lpthread -lm
   ./stats 5 10 15 20 25

6. fcfs.c       — CPU Scheduling: FCFS
   gcc fcfs.c -o fcfs
   ./fcfs

7. sjfs.c       — CPU Scheduling: SJF
   gcc sjfs.c -o sjfs
   ./sjfs

8. pr.c         — CPU Scheduling: Priority
   gcc pr.c -o pr
   ./pr

9. rr.c         — CPU Scheduling: Round Robin
   gcc rr.c -o rr
   ./rr

10. banker.c    — Banker's Algorithm
    gcc banker.c -o banker
    ./banker

11. fifo.c      — Page Replacement: FIFO
    gcc fifo.c -o fifo
    ./fifo

12. lru.c       — Page Replacement: LRU
    gcc lru.c -o lru
    ./lru

13. sstf.c      — Disk Scheduling: SSTF
    gcc sstf.c -o sstf
    ./sstf

14. look.c      — Disk Scheduling: LOOK
    gcc look.c -o look
    ./look

15. cscan.c     — Disk Scheduling: C-SCAN
    gcc cscan.c -o cscan
    ./cscan

=========================================
NOTES:
- Threads always need:  -lpthread
- Math always needs:    -lm
- Both needed for stats.c
=========================================

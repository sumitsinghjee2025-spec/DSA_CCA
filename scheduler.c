#include <stdio.h>
#include <stdlib.h>

typedef struct ProcessNode {
    int processId;
    int burstTime;
    int remainingTime;
    struct ProcessNode *next;
} ProcessNode;

// Add a process at the end of the circular linked list.
void addProcess(ProcessNode **last, int id, int burst) {
    ProcessNode *node = malloc(sizeof(ProcessNode));

    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    node->processId = id;
    node->burstTime = burst;
    node->remainingTime = burst;

    if (*last == NULL) {
        node->next = node;       // The first node points to itself.
        *last = node;
    } else {
        node->next = (*last)->next;
        (*last)->next = node;
        *last = node;            // The new node becomes the last node.
    }
}

void displayList(ProcessNode *last) {
    if (last == NULL) {
        printf("List: empty\n");
        return;
    }

    printf("List: ");
    ProcessNode *current = last->next;  // First node.

    do {
        printf("P%d(%d) ", current->processId, current->remainingTime);
        current = current->next;
    } while (current != last->next);

    printf("\n");
}

void runScheduler(ProcessNode **last, int quantum) {
    if (quantum <= 0) {
        printf("Quantum must be positive.\n");
        return;
    }

    if (*last == NULL) {
        printf("No processes to schedule.\n");
        return;
    }

    // Find the largest process ID so timing arrays can be indexed by ID.
    int maxId = 0;
    ProcessNode *scan = (*last)->next;

    do {
        if (scan->processId > maxId) {
            maxId = scan->processId;
        }
        scan = scan->next;
    } while (scan != (*last)->next);

    int *completion = calloc((size_t)maxId + 1, sizeof(int));
    int *burst = calloc((size_t)maxId + 1, sizeof(int));

    if (completion == NULL || burst == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        free(completion);
        free(burst);
        exit(EXIT_FAILURE);
    }

    scan = (*last)->next;
    do {
        burst[scan->processId] = scan->burstTime;
        scan = scan->next;
    } while (scan != (*last)->next);

    int currentTime = 0;
    ProcessNode *current = (*last)->next;
    ProcessNode *previous = *last;

    while (*last != NULL) {
        int used = current->remainingTime < quantum
                       ? current->remainingTime
                       : quantum;

        current->remainingTime -= used;
        currentTime += used;

        printf("P%d runs for %d", current->processId, used);

        if (current->remainingTime == 0) {
            completion[current->processId] = currentTime;
            printf(" and finishes.\n");

            if (current->next == current) {
                // This was the only node in the list.
                free(current);
                *last = NULL;
                current = NULL;
                previous = NULL;
            } else {
                ProcessNode *nextNode = current->next;
                previous->next = nextNode;

                if (current == *last) {
                    // The last node was removed.
                    *last = previous;
                }

                free(current);
                current = nextNode;
            }
        } else {
            printf("; remaining time = %d\n", current->remainingTime);
            previous = current;
            current = current->next;
        }

        displayList(*last);
    }

    printf("\nProcess timing results:\n");
    printf("Process  Burst  Completion  Turnaround  Waiting\n");

    for (int id = 1; id <= maxId; id++) {
        if (burst[id] == 0) {
            continue;
        }

        int turnaround = completion[id];  // All processes arrive at time 0.
        int waiting = turnaround - burst[id];

        printf("P%d       %5d  %10d  %10d  %7d\n",
               id, burst[id], completion[id], turnaround, waiting);
    }

    free(completion);
    free(burst);
}

int main(void) {
    ProcessNode *last = NULL;

    addProcess(&last, 1, 5);
    addProcess(&last, 2, 3);
    addProcess(&last, 3, 8);
    addProcess(&last, 4, 2);

    printf("Initial ");
    displayList(last);

    runScheduler(&last, 3);
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SIZE 100

struct Node {
    int pid;
    char name[50];
    int burst;
    int executed;
    int io_start;
    int io_duration;
    int io_left;
    int arrival;
    int completion;
    int killed;
    struct Node *next;
    struct Node *hash_next;
};

struct Queue {
    struct Node *front;
    struct Node *rear;
};

struct Kill {
    int pid;
    int time;
    struct Kill *next;
};

struct Node *head[SIZE] = {NULL};

struct Queue ready = {NULL, NULL};
struct Queue waiting = {NULL, NULL};
struct Queue terminated = {NULL, NULL};

struct Node *running = NULL;
struct Kill *kill_head = NULL;

int timer = 0;
int active = 0;

int hash(int pid) {
    return pid % SIZE;
}

void insert_hash(struct Node *p) {
    int h = hash(p->pid);

    p->hash_next = head[h];
    head[h] = p;
}

struct Node *search(int pid) {
    if (pid < 0)
        return NULL;

    int h = hash(pid);
    struct Node *temp = head[h];

    while (temp != NULL) {
        if (temp->pid == pid)
            return temp;

        temp = temp->hash_next;
    }

    return NULL;
}

void enqueue(struct Queue *q, struct Node *p) {
    p->next = NULL;

    if (q->front == NULL) {
        q->front = p;
        q->rear = p;
    }
    else {
        q->rear->next = p;
        q->rear = p;
    }
}

struct Node *dequeue(struct Queue *q) {
    if (q->front == NULL)
        return NULL;

    struct Node *temp = q->front;

    q->front = q->front->next;

    if (q->front == NULL)
        q->rear = NULL;

    temp->next = NULL;

    return temp;
}

void remove_node(struct Queue *q, struct Node *p) {
    struct Node *temp = q->front;
    struct Node *prev = NULL;

    while (temp != NULL) {
        if (temp == p) {
            if (prev == NULL)
                q->front = temp->next;
            else
                prev->next = temp->next;

            if (q->rear == temp)
                q->rear = prev;

            temp->next = NULL;

            return;
        }

        prev = temp;
        temp = temp->next;
    }
}

void create(char name[], int pid, int burst,
            int io_start, int io_duration) {

    if (pid < 0 || burst <= 0 ||
        io_start < 0 || io_duration < 0 ||
        (io_duration > 0 && io_start >= burst)) {

        printf("Invalid process details\n");
        return;
    }

    if (search(pid) != NULL) {
        printf("PID already exists\n");
        return;
    }

    struct Node *p = calloc(1, sizeof(struct Node));

    if (p == NULL)
        return;

    strcpy(p->name, name);

    p->pid = pid;
    p->burst = burst;
    p->executed = 0;
    p->io_start = io_start;
    p->io_duration = io_duration;
    p->arrival = timer;
    p->completion = -1;

    insert_hash(p);
    enqueue(&ready, p);

    active++;
}

void terminate(struct Node *p, int killed) {
    if (p == NULL || p->completion != -1)
        return;

    if (running == p)
        running = NULL;
    else {
        remove_node(&ready, p);
        remove_node(&waiting, p);
    }

    p->completion = timer;
    p->killed = killed;

    enqueue(&terminated, p);

    active--;

    if (killed)
        printf("[%d] %s KILLED\n", timer, p->name);
    else
        printf("[%d] %s COMPLETED\n", timer, p->name);
}

void add_kill(int pid, int time) {
    if (pid < 0 || time < timer)
        return;

    struct Kill *new = malloc(sizeof(struct Kill));

    if (new == NULL)
        return;

    new->pid = pid;
    new->time = time;
    new->next = kill_head;

    kill_head = new;
}

void check_kill() {
    struct Kill *temp = kill_head;

    while (temp != NULL) {
        if (temp->time == timer) {
            struct Node *p = search(temp->pid);

            terminate(p, 1);
        }

        temp = temp->next;
    }
}

void start_io() {
    running->io_left = running->io_duration;
    running->io_start = -1;

    printf("[%d] %s started I/O\n",
           timer, running->name);

    enqueue(&waiting, running);

    running = NULL;
}

void update_io() {
    struct Node *temp = waiting.front;
    struct Node *prev = NULL;

    while (temp != NULL) {
        struct Node *next = temp->next;

        temp->io_left--;

        if (temp->io_left == 0) {
            if (prev == NULL)
                waiting.front = next;
            else
                prev->next = next;

            if (waiting.rear == temp)
                waiting.rear = prev;

            enqueue(&ready, temp);

            printf("[%d] %s completed I/O\n",
                   timer, temp->name);
        }
        else {
            prev = temp;
        }

        temp = next;
    }
}

void schedule() {
    check_kill();

    if (active == 0)
        return;

    while (running == NULL && ready.front != NULL) {
        running = dequeue(&ready);

        if (running->io_start == 0 &&
            running->io_duration > 0)
            start_io();
    }

    if (running != NULL) {
        running->executed++;

        printf("[%d-%d] CPU: %s (%d/%d)\n",
               timer, timer + 1,
               running->name,
               running->executed,
               running->burst);
    }
    else {
        printf("[%d-%d] CPU IDLE\n",
               timer, timer + 1);
    }

    sleep(1);

    timer++;

    update_io();

    if (running != NULL) {
        if (running->executed == running->burst) {
            terminate(running, 0);
        }
        else if (running->executed == running->io_start &&
                 running->io_duration > 0) {
            start_io();
        }
    }
}

void inspect(int pid) {
    struct Node *p = search(pid);

    if (p == NULL) {
        printf("Process not found\n");
        return;
    }

    printf("PID: %d\n", p->pid);
    printf("Name: %s\n", p->name);
    printf("Burst: %d\n", p->burst);
    printf("Executed: %d\n", p->executed);
    printf("Remaining CPU: %d\n",
           p->burst - p->executed);

    if (p->completion != -1)
        printf("State: TERMINATED\n");
    else if (p == running)
        printf("State: RUNNING\n");
    else if (p->io_left > 0)
        printf("State: WAITING\n");
    else
        printf("State: READY\n");
}

void display(struct Queue *q) {
    struct Node *temp = q->front;

    while (temp != NULL) {
        printf("%s(%d) -> ",
               temp->name, temp->pid);

        temp = temp->next;
    }

    printf("NULL\n");
}

void status() {
    printf("Time: %d\n", timer);

    printf("Running: %s\n",
           running ? running->name : "IDLE");

    printf("Ready: ");
    display(&ready);

    printf("Waiting: ");
    display(&waiting);

    printf("Terminated: ");
    display(&terminated);
}

void results() {
    printf("\nFINAL RESULTS\n\n");

    printf("PID\tName\tCPU\tIO\tTAT\tWT\tStatus\n");

    while (terminated.front != NULL) {
        struct Node *p = dequeue(&terminated);

        if (p->killed) {
            printf("%d\t%s\t%d\t%d\t-\t-\tKILLED at %d\n",
                   p->pid, p->name, p->burst,
                   p->io_duration, p->completion);
        }
        else {
            int tat = p->completion - p->arrival;
            int wt = tat - p->burst;

            printf("%d\t%s\t%d\t%d\t%d\t%d\tOK\n",
                   p->pid, p->name, p->burst,
                   p->io_duration, tat, wt);
        }
    }

    printf("\nTotal Time: %d\n", timer);
}

void free_all() {
    for (int i = 0; i < SIZE; i++) {
        while (head[i] != NULL) {
            struct Node *temp = head[i];

            head[i] = head[i]->hash_next;

            free(temp);
        }
    }

    while (kill_head != NULL) {
        struct Kill *temp = kill_head;

        kill_head = kill_head->next;

        free(temp);
    }
}

int main() {
    char line[200];
    char name[50];
    char io1[20], io2[20];

    int pid, burst, time;

    printf("Enter process details (END to finish):\n");

    while (fgets(line, sizeof(line), stdin)) {
        line[strcspn(line, "\r\n")] = '\0';

        if (strcmp(line, "END") == 0)
            break;

        if (sscanf(line, "KILL %d %d", &pid, &time) == 2 ||
            sscanf(line, "kill %d %d", &pid, &time) == 2) {

            add_kill(pid, time);
        }
        else if (sscanf(line, "%49s %d %d %19s %19s",
                        name, &pid, &burst,
                        io1, io2) == 5) {

            create(name, pid, burst,
                   atoi(io1), atoi(io2));
        }
        else {
            printf("Invalid input\n");
        }
    }

    printf("Commands: RUN, STEP, STATUS, INSPECT, KILL, CREATE\n");

    while (active > 0) {
        printf("Time %d > ", timer);
        fflush(stdout);

        if (!fgets(line, sizeof(line), stdin)) {
            while (active > 0)
                schedule();

            break;
        }

        line[strcspn(line, "\r\n")] = '\0';

        if (strcmp(line, "RUN") == 0) {
            while (active > 0)
                schedule();
        }
        else if (strcmp(line, "STEP") == 0)
            schedule();

        else if (strcmp(line, "STATUS") == 0)
            status();

        else if (sscanf(line, "INSPECT %d", &pid) == 1)
            inspect(pid);

        else if (sscanf(line, "KILL %d %d", &pid, &time) == 2)
            add_kill(pid, time);

        else if (sscanf(line,
                        "CREATE %49s %d %d %19s %19s",
                        name, &pid, &burst,
                        io1, io2) == 5) {

            create(name, pid, burst,
                   atoi(io1), atoi(io2));
        }
        else {
            printf("Invalid command\n");
        }
    }

    results();
    free_all();

    return 0;
}

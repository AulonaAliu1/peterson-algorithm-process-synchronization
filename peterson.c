#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdatomic.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#define ITERATIONS 100000

typedef struct {
    atomic_bool flag[2];
    atomic_int turn;
    atomic_int counter;
} SharedData;

void enter_region(SharedData *s, int i) {
    int j = 1 - i;

    atomic_store(&s->flag[i], true);
    atomic_store(&s->turn, j);

    while (atomic_load(&s->flag[j]) &&
           atomic_load(&s->turn) == j) {
    }
}

void leave_region(SharedData *s, int i) {
    atomic_store(&s->flag[i], false);
}
void process(SharedData *s, int i, bool use_peterson) {
    for (int k = 0; k < ITERATIONS; k++) {

        if (use_peterson)
            enter_region(s, i);

    
        int value = atomic_load_explicit(
            &s->counter, memory_order_relaxed);

        atomic_store_explicit(
            &s->counter, value + 1, memory_order_relaxed);

        if (use_peterson)
            leave_region(s, i);
    }
}
int main(int argc, char *argv[]) {

    bool use_peterson = !(argc > 1 &&
        strcmp(argv[1], "--without") == 0);

    SharedData *s = mmap(
        NULL, sizeof(*s),
        PROT_READ | PROT_WRITE,
        MAP_SHARED | MAP_ANONYMOUS, -1, 0
    );

    if (s == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    atomic_init(&s->flag[0], false);
    atomic_init(&s->flag[1], false);
    atomic_init(&s->turn, 0);
    atomic_init(&s->counter, 0);

    if (!atomic_is_lock_free(&s->flag[0]) ||
        !atomic_is_lock_free(&s->flag[1]) ||
        !atomic_is_lock_free(&s->turn) ||
        !atomic_is_lock_free(&s->counter)) {
        fprintf(stderr, "Lock-free atomics required.\n");
        munmap(s, sizeof(*s));
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        munmap(s, sizeof(*s));
        return 1;
    }

    if (pid == 0) {
        process(s, 1, use_peterson);
        _exit(0);
    }

    process(s, 0, use_peterson);

    int status;

    if (waitpid(pid, &status, 0) < 0 ||
        !WIFEXITED(status) ||
        WEXITSTATUS(status) != 0) {
        fprintf(stderr, "Child process failed.\n");
        munmap(s, sizeof(*s));
        return 1;
    }

    printf("Expected: %d\n", 2 * ITERATIONS);
    printf("Actual: %d\n", atomic_load(&s->counter));

    munmap(s, sizeof(*s));

    return 0;
}
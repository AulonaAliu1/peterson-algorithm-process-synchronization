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
        // Busy waiting
    }
}

void leave_region(SharedData *s, int i) {
    atomic_store(&s->flag[i], false);
}

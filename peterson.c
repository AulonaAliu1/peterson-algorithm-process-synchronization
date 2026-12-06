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

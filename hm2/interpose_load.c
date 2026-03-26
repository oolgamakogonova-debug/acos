#define _GNU_SOURCE
#include <stdio.h>
#include <dlfcn.h>

void bill() {
    printf("bill is called (load-time interposed)\n");
    void (*orig)() = dlsym(RTLD_NEXT, "bill");
    if (orig) orig();
}

void sam() {
    printf("sam is called (load-time interposed)\n");
    void (*orig)() = dlsym(RTLD_NEXT, "sam");
    if (orig) orig();
}

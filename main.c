#include "storage.h"
#include "ui.h"
#include <stdio.h>
int main(int argc, char **argv) {
    Planner p; const char *path = argc == 2 ? argv[1] : "tasks.txt";
    if (argc > 2) { fprintf(stderr,"Usage: %s [data-file]\n",argv[0]); return 2; }
    planner_init(&p);
    if (!storage_load(&p,path)) { fprintf(stderr,"Cannot read task file: %s\n",path); return 1; }
    return ui_run(&p,path);
}

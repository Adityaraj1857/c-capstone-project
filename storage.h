#ifndef STORAGE_H
#define STORAGE_H
#include "task.h"
/* 1 = success, 0 = error; missing file is an empty planner. */
int storage_load(Planner *p, const char *path);
int storage_save(const Planner *p, const char *path);
#endif

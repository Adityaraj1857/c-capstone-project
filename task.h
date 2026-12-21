#ifndef TASK_H
#define TASK_H
#include <stddef.h>
#define MAX_TASKS 100
#define TITLE_SIZE 101
typedef struct { int id; char title[TITLE_SIZE]; char due[11]; int priority; int done; } Task;
typedef struct { Task items[MAX_TASKS]; size_t count; int next_id; } Planner;
void planner_init(Planner *p);
int task_add(Planner *p, const char *title, const char *due, int priority);
Task *task_find(Planner *p, int id);
int task_delete(Planner *p, int id);
int valid_date(const char *s);
#endif

#include "task.h"
#include <limits.h>
#include <string.h>

void planner_init(Planner *p) { p->count = 0; p->next_id = 1; }
int valid_date(const char *s) {
    int y, m, d, i, days;
    static const int md[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (strlen(s) != 10 || s[4] != '-' || s[7] != '-') return 0;
    for (i = 0; i < 10; ++i) if (i != 4 && i != 7 && (s[i] < '0' || s[i] > '9')) return 0;
    y = (s[0]-'0')*1000+(s[1]-'0')*100+(s[2]-'0')*10+s[3]-'0';
    m = (s[5]-'0')*10+s[6]-'0'; d = (s[8]-'0')*10+s[9]-'0';
    if (y < 1 || m < 1 || m > 12) return 0;
    days = md[m] + (m == 2 && (y%400 == 0 || (y%4 == 0 && y%100 != 0)));
    return d >= 1 && d <= days;
}
int task_add(Planner *p, const char *title, const char *due, int priority) {
    Task *t; size_t n = strlen(title);
    if (p->count == MAX_TASKS || p->next_id == INT_MAX || n == 0 || n >= TITLE_SIZE || strpbrk(title, "|\r\n") || !valid_date(due) || priority < 1 || priority > 3) return 0;
    t = &p->items[p->count++]; t->id = p->next_id++;
    memcpy(t->title, title, n+1); memcpy(t->due, due, 11); t->priority = priority; t->done = 0; return 1;
}
Task *task_find(Planner *p, int id) { size_t i; for (i=0; i<p->count; ++i) if (p->items[i].id == id) return &p->items[i]; return NULL; }
int task_delete(Planner *p, int id) { size_t i; for (i=0; i<p->count; ++i) if (p->items[i].id == id) { memmove(&p->items[i], &p->items[i+1], (p->count-i-1)*sizeof(Task)); --p->count; return 1; } return 0; }

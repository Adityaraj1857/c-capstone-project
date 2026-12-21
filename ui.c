#include "ui.h"
#include "input.h"
#include "storage.h"
#include <stdio.h>
void ui_list(const Planner *p) {
    size_t i; if (!p->count) { puts("No tasks."); return; }
    puts("ID | Title | Due | Priority | Status");
    for (i=0; i<p->count; ++i) { const Task *t=&p->items[i]; printf("%d | %s | %s | %d | %s\n",t->id,t->title,t->due,t->priority,t->done ? "Done" : "Pending"); }
}
int ui_run(Planner *p, const char *path) {
    int choice, r, id, priority; char title[TITLE_SIZE], due[32]; Task *t; Planner before;
    for (;;) {
        puts("\n1 Add  2 List  3 Toggle status  4 Delete  0 Exit");
        r=read_int("Choice: ",&choice); if (!r) return 0; if (r<0) continue;
        if (choice==0) return 0;
        if (choice==2) { ui_list(p); continue; }
        before = *p;
        if (choice==1) {
            r=read_line("Title: ",title,sizeof title); if (!r) return 0; if (r<0) continue;
            r=read_line("Due date (YYYY-MM-DD): ",due,sizeof due); if (!r) return 0; if (r<0) continue;
            r=read_int("Priority (1=high, 2=medium, 3=low): ",&priority); if (!r) return 0; if (r<0) continue;
            if (!task_add(p,title,due,priority)) { puts("Invalid task or task limit reached."); continue; }
        } else if (choice==3 || choice==4) {
            r=read_int("Task ID: ",&id); if (!r) return 0; if (r<0) continue;
            t=task_find(p,id); if (!t) { puts("Task not found."); continue; }
            if (choice==3) t->done=!t->done; else task_delete(p,id);
        } else { puts("Invalid choice."); continue; }
        if (!storage_save(p,path)) { *p=before; fputs("Save failed; change was not kept.\n",stderr); return 1; }
        puts("Saved.");
    }
}

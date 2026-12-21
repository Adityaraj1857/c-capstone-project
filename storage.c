#include "storage.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif
int storage_load(Planner *p, const char *path)
{
    FILE *f = fopen(path, "r");
    char line[256], title[TITLE_SIZE], due[11], extra;
    int id, pr, done, next;
    Planner tmp;
    if (!f)
        return errno == ENOENT;
    planner_init(&tmp);
    if (!fgets(line, sizeof line, f) || sscanf(line, "PLANNER1 %d %c", &next, &extra) != 1 || next < 1)
    {
        fclose(f);
        return 0;
    }
    while (fgets(line, sizeof line, f))
    {
        if (!strchr(line, '\n') && !feof(f))
        {
            fclose(f);
            return 0;
        }
        if (sscanf(line, "%d|%100[^|]|%10[^|]|%d|%d %c", &id, title, due, &pr, &done, &extra) != 5 || id < 1 || id >= next || (done != 0 && done != 1) || task_find(&tmp, id) || !task_add(&tmp, title, due, pr))
        {
            fclose(f);
            return 0;
        }
        tmp.items[tmp.count - 1].id = id;
        tmp.items[tmp.count - 1].done = done;
    }
    {
        int bad = ferror(f);
        if (fclose(f) != 0 || bad)
            return 0;
    }
    tmp.next_id = next;
    *p = tmp;
    return 1;
}
int storage_save(const Planner *p, const char *path)
{
    char temp[1024];
    FILE *f;
    size_t i;
    int ok = 1;
    if (snprintf(temp, sizeof temp, "%s.tmp", path) >= (int)sizeof temp)
        return 0;
    f = fopen(temp, "w");
    if (!f)
        return 0;
    if (fprintf(f, "PLANNER1 %d\n", p->next_id) < 0)
        ok = 0;
    for (i = 0; i < p->count; ++i)
    {
        const Task *t = &p->items[i];
        if (fprintf(f, "%d|%s|%s|%d|%d\n", t->id, t->title, t->due, t->priority, t->done) < 0)
            ok = 0;
    }
    if (fclose(f) != 0)
        ok = 0;
    if (!ok)
    {
        remove(temp);
        return 0;
    }
    /* Windows rename cannot replace an existing file. */
#ifdef _WIN32
    if (!MoveFileExA(temp, path, MOVEFILE_REPLACE_EXISTING))
    {
        remove(temp);
        return 0;
    }
#else
    if (rename(temp, path) != 0)
    {
        remove(temp);
        return 0;
    }
#endif
    return 1;
}

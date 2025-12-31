#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[12];
    char id[21];
    char time[6];
    int order;
} Sub;

typedef struct Person {
    char id[21];
    char name[12];
    int blocked;
    int sick;
    struct Person *next;
} Person;

#define HB 32768
#define MAXP 30005

static Person *hb[HB];
static Person *pool;
static int poolCnt = 0;
static Person *sickList[MAXP];
static int sickCnt = 0;
static Sub *subs;

static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static int gc(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof ibuf, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static long long readInt(void) {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}
static int readWord(char *s, int cap) {
    int c = gc();
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = gc();
    int n = 0;
    while (c != -1 && c != ' ' && c != '\n' && c != '\r' && c != '\t') {
        if (n < cap - 1) s[n++] = (char)c;
        c = gc();
    }
    s[n] = '\0';
    return n;
}

static unsigned hashId(const char *s) {
    unsigned h = 2166136261u;
    while (*s) {
        h ^= (unsigned char)*s++;
        h *= 16777619u;
    }
    return h;
}

static Person *getOrCreate(const char *id) {
    unsigned h = hashId(id) & (HB - 1);
    for (Person *p = hb[h]; p; p = p->next)
        if (strcmp(p->id, id) == 0) return p;
    Person *p = &pool[poolCnt++];
    strcpy(p->id, id);
    p->name[0] = '\0';
    p->blocked = 0;
    p->sick = 0;
    p->next = hb[h];
    hb[h] = p;
    return p;
}

static int cmpSub(const void *pa, const void *pb) {
    const Sub *a = (const Sub *)pa, *b = (const Sub *)pb;
    int c = strcmp(a->time, b->time);
    if (c != 0) return c;
    return (a->order > b->order) - (a->order < b->order);
}

int main(void) {
    int D = (int)readInt();
    int P = (int)readInt();
    if (D <= 0) return 0;

    subs = (Sub *)malloc(sizeof(Sub) * 1005);
    pool = (Person *)malloc(sizeof(Person) * (size_t)MAXP);

    for (int t = 1; t <= D; ++t) {
        int rep = (int)readInt();
        int peo = (int)readInt();
        int cnt = 0;
        for (int j = 1; j <= rep; ++j) {
            char name[12], id[21], tm[6];
            readWord(name, 12);
            readWord(id, 21);
            int heal = (int)readInt();
            readWord(tm, 6);

            int len = (int)strlen(id);
            int valid = (len == 18);
            for (int k = 0; valid && k < 18; ++k)
                if (id[k] < '0' || id[k] > '9') valid = 0;
            if (!valid) continue;

            Person *p = getOrCreate(id);
            if (heal && !p->sick) {
                p->sick = 1;
                strcpy(p->name, name);
                sickList[sickCnt++] = p;
            }
            strcpy(subs[cnt].name, name);
            strcpy(subs[cnt].id, id);
            strcpy(subs[cnt].time, tm);
            subs[cnt].order = j;
            ++cnt;
        }

        qsort(subs, (size_t)cnt, sizeof(Sub), cmpSub);
        for (int k = 0; k < cnt; ++k) {
            if (peo == 0) break;
            Person *p = getOrCreate(subs[k].id);
            if (p->blocked <= t) {
                printf("%s %s\n", subs[k].name, subs[k].id);
                p->blocked = t + P + 1;
                --peo;
            }
        }
    }

    for (int i = 0; i < sickCnt; ++i)
        printf("%s %s\n", sickList[i]->name, sickList[i]->id);
    return 0;
}

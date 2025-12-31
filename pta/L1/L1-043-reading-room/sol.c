#include <stdio.h>
#include <string.h>

#define MAXID 1001

static int borrowed[MAXID];
static int startTime[MAXID];

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    while (N--) {
        int count = 0, total = 0;
        memset(borrowed, 0, sizeof borrowed);
        memset(startTime, 0, sizeof startTime);

        int id;
        while (scanf("%d", &id) == 1) {
            char key;
            char buf[16];
            if (scanf(" %c", &key) != 1) break;
            if (scanf("%15s", buf) != 1) break;
            int hh = (buf[0] - '0') * 10 + (buf[1] - '0');
            int mm = (buf[3] - '0') * 10 + (buf[4] - '0');
            if (id == 0) break;

            int t = hh * 60 + mm;
            if (key == 'S') {
                borrowed[id] = 1;
                startTime[id] = t;
            } else if (key == 'E') {
                if (borrowed[id]) {
                    ++count;
                    total += t - startTime[id];
                    borrowed[id] = 0;
                }
            }
        }

        int average = 0;
        if (count > 0)
            average = (total + count / 2) / count;
        printf("%d %d\n", count, average);
    }
    return 0;
}

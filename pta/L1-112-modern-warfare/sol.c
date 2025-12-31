#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
    int row;
    int col;
    int idx;
} Cell;

static int cmp_cell(const void *pa, const void *pb) {
    const Cell *x = (const Cell *)pa;
    const Cell *y = (const Cell *)pb;
    if (x->value != y->value) return y->value - x->value;  /* 价值降序 */
    return x->idx - y->idx;                                /* 同价值保持原序 */
}

int main(void) {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    if (n <= 0 || m <= 0) return 0;

    long long total = (long long)n * m;
    int *a = (int *)malloc((size_t)total * sizeof(int));
    Cell *cells = (Cell *)malloc((size_t)total * sizeof(Cell));
    char *rowRemoved = (char *)calloc((size_t)n, 1);
    char *colRemoved = (char *)calloc((size_t)m, 1);
    if (a == NULL || cells == NULL || rowRemoved == NULL || colRemoved == NULL) return 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            scanf("%d", &a[(long long)i * m + j]);
            Cell *c = &cells[(long long)i * m + j];
            c->value = a[(long long)i * m + j];
            c->row = i;
            c->col = j;
            c->idx = i * m + j;
        }
    }

    qsort(cells, (size_t)total, sizeof(Cell), cmp_cell);

    int pos = 0;
    for (int step = 0; step < k; ++step) {
        while (pos < total && (rowRemoved[cells[pos].row] || colRemoved[cells[pos].col])) ++pos;
        if (pos >= total) break;
        rowRemoved[cells[pos].row] = 1;
        colRemoved[cells[pos].col] = 1;
        ++pos;
    }

    for (int i = 0; i < n; ++i) {
        if (rowRemoved[i]) continue;
        int first = 1;
        for (int j = 0; j < m; ++j) {
            if (colRemoved[j]) continue;
            if (!first) putchar(' ');
            printf("%d", a[(long long)i * m + j]);
            first = 0;
        }
        putchar('\n');
    }

    free(a);
    free(cells);
    free(rowRemoved);
    free(colRemoved);
    return 0;
}

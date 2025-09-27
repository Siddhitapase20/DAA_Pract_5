#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int v;
    char d;
} Cell;

void LRS(char X[], int m, Cell cost[MAX][MAX]) {
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= m; j++) {
            if (i == 0 || j == 0) {
                cost[i][j].v = 0;
                cost[i][j].d = 'H';
            }
        }
    }

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= m; j++) {
            if (X[i-1] == X[j-1] && i != j) {
                cost[i][j].v = cost[i-1][j-1].v + 1;
                cost[i][j].d = 'D';
            } else {
                if (cost[i-1][j].v >= cost[i][j-1].v) {
                    cost[i][j].v = cost[i-1][j].v;
                    cost[i][j].d = 'U';
                } else {
                    cost[i][j].v = cost[i][j-1].v;
                    cost[i][j].d = 'S';
                }
            }
        }
    }

    printf("Cost Matrix (LRS Lengths):\n");
    printf("    ");
    for (int i = 0; i < m; i++) {
        printf("%c ", X[i]);
    }
    printf("\n");

    for (int i = 0; i <= m; i++) {
        if (i == 0) {
            printf("  ");
        } else {
            printf("%c ", X[i-1]);
        }

        for (int j = 0; j <= m; j++) {
            printf("%d ", cost[i][j].v);
        }
        printf("\n");
    }
}

void Print_LRS(int i, int j, Cell cost[MAX][MAX], char X[]) {
    if (i == 0 || j == 0) {
        return;
    }

    if (cost[i][j].d == 'D') {
        Print_LRS(i-1, j-1, cost, X);
        printf("%c", X[i-1]);
    } else if (cost[i][j].d == 'U') {
        Print_LRS(i-1, j, cost, X);
    } else {
        Print_LRS(i, j-1, cost, X);
    }
}

int main() {
    char X[] = "AABCBDC";
    int m = strlen(X);

    Cell cost[MAX][MAX];

    printf("\nTask 2: Longest Repeating Subsequence (LRS)\n");
    LRS(X, m, cost);

    printf("LRS: ");
    Print_LRS(m, m, cost, X);
    printf("\n");
    printf("Length of LRS: %d\n", cost[m][m].v);

    return 0;
}

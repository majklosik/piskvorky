#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef enum {
    EMPTY,
    PLAYER_X,
    PLAYER_O
} Player;

// Vymazání bufferu
void clearBuffer() {
    int characters;
    while (1) {
        characters = getchar();
        if (characters == '\n' || characters == EOF) {
            break;
        }
    }
}

// Bezpečné načtení čísla
int getNumber(char text[]) {
    int number;
    int ok;

    while (1) {
        printf("%s", text);
        ok = scanf("%d", &number);

        if (ok == 1) {
            clearBuffer();
            return number;
        } else {
            printf("Wrong input! Try again.\n");
            clearBuffer();
        }
    }
}

// Vykreslení pole
void printBoard(Player board[MAX][MAX], int rows, int cols) {
    printf("\n    ");

    int j;
    for (j = 0; j < cols; j++) {
        printf(" %2d ", j + 1);
    }

    printf("\n    ");
    for (j = 0; j < cols; j++) {
        printf("----");
    }
    printf("-\n");

    int i;
    for (i = 0; i < rows; i++) {
        printf("%2d |", i + 1);

        for (j = 0; j < cols; j++) {

            if (board[i][j] == PLAYER_X) {
                printf(" X |");
            }
            else if (board[i][j] == PLAYER_O) {
                printf(" O |");
            }
            else {
                printf("   |");
            }
        }

        printf("\n    ");

        for (j = 0; j < cols; j++) {
            printf("----");
        }
        printf("-\n");
    }
}

// Kontrola jednoho směru (víc if styl)
int checkDirection(Player board[MAX][MAX], int rows, int cols,
                   int r, int c, int dr, int dc, Player p) {

    int count = 0;
    int nr = r;
    int nc = c;

    while (1) {
        nr = nr + dr;
        nc = nc + dc;

        if (nr < 0) break;
        if (nr >= rows) break;
        if (nc < 0) break;
        if (nc >= cols) break;

        if (board[nr][nc] == p) {
            count++;
        } else {
            break;
        }
    }

    return count;
}

// Kontrola výhry (víc rozepsaná)
int checkWin(Player board[MAX][MAX], int rows, int cols,
             int r, int c, Player p, int winLen) {

    int total;

    // svisle
    total = 1;
    total += checkDirection(board, rows, cols, r, c, 1, 0, p);
    total += checkDirection(board, rows, cols, r, c, -1, 0, p);
    if (total >= winLen) return 1;

    // vodorovne
    total = 1;
    total += checkDirection(board, rows, cols, r, c, 0, 1, p);
    total += checkDirection(board, rows, cols, r, c, 0, -1, p);
    if (total >= winLen) return 1;

    // diagonala \
    total = 1;
    total += checkDirection(board, rows, cols, r, c, 1, 1, p);
    total += checkDirection(board, rows, cols, r, c, -1, -1, p);
    if (total >= winLen) return 1;

    // diagonala /
    total = 1;
    total += checkDirection(board, rows, cols, r, c, 1, -1, p);
    total += checkDirection(board, rows, cols, r, c, -1, 1, p);
    if (total >= winLen) return 1;

    return 0;
}

int main() {
    Player board[MAX][MAX];

    int rows = getNumber("Rows: ");
    int cols = getNumber("Columns: ");
    int winLen = getNumber("Win length: ");

    if (rows <= 0 || cols <= 0) {
        printf("Invalid size!\n");
        return 1;
    }

    if (rows > MAX || cols > MAX) {
        printf("Too big!\n");
        return 1;
    }

    if (winLen > rows && winLen > cols) {
        printf("Win condition too big!\n");
        return 1;
    }

    int i, j;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            board[i][j] = EMPTY;
        }
    }

    Player current = PLAYER_X;

    while (1) {
        printBoard(board, rows, cols);

        int r = getNumber("Row: ");
        int c = getNumber("Column: ");

        r = r - 1;
        c = c - 1;

        if (r < 0 || r >= rows) {
            printf("Bad row!\n");
            continue;
        }

        if (c < 0 || c >= cols) {
            printf("Bad column!\n");
            continue;
        }

        if (board[r][c] != EMPTY) {
            printf("Already used!\n");
            continue;
        }

        if (current == PLAYER_X) {
            board[r][c] = PLAYER_X;
        } else {
            board[r][c] = PLAYER_O;
        }

        if (checkWin(board, rows, cols, r, c, current, winLen) == 1) {
            printBoard(board, rows, cols);

            if (current == PLAYER_X) {
                printf("Player X wins!\n");
            } else {
                printf("Player O wins!\n");
            }

            break;
        }

        if (current == PLAYER_X) {
            current = PLAYER_O;
        } else {
            current = PLAYER_X;
        }
    }

    return 0;
}
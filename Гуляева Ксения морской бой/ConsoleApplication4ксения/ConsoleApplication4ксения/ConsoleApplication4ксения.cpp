#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

const int N = 12;
const char* COLS = "АБВГДЕЖЗИК";

int getColIndex(unsigned char ch) {
    if (ch >= 224 && ch <= 255) {
        ch -= 32;
    }
    else if (ch == 184) {
        ch = 197;
    }
    for (int i = 0; i < 10; i++) {
        if ((unsigned char)COLS[i] == ch) {
            return i + 1;
        }
    }
    return -1;
}

void initBoard(char b[12][12]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            b[i][j] = (i == 0 || i == 11 || j == 0 || j == 11) ? ' ' : '.';
}

bool canPlace(char b[12][12], int r, int c, int len, int horiz) {
    for (int i = 0; i < len; i++) {
        int nr = r + (horiz ? 0 : i), nc = c + (horiz ? i : 0);
        if (nr < 1 || nr > 10 || nc < 1 || nc > 10) return false;
        for (int dr = -1; dr <= 1; dr++)
            for (int dc = -1; dc <= 1; dc++)
                if (b[nr + dr][nc + dc] == '#') return false;
    }
    return true;
}

void placeShip(char b[12][12], int r, int c, int len, int horiz) {
    for (int i = 0; i < len; i++)
        b[r + (horiz ? 0 : i)][c + (horiz ? i : 0)] = '#';
}

void autoPlace(char b[12][12]) {
    int fleet[5] = { 0, 4, 3, 2, 1 };
    for (int len = 4; len >= 1; len--) {
        int placed = 0;
        while (placed < fleet[len]) {
            int r = rand() % 10 + 1;
            int c = rand() % 10 + 1;
            int h = rand() % 2;
            if (canPlace(b, r, c, len, h)) {
                placeShip(b, r, c, len, h);
                placed++;
            }
        }
    }
}

void countShips(char b[12][12], int s[5]) {
    for (int i = 0; i < 5; i++) s[i] = 0;
    for (int r = 1; r <= 10; r++) {
        for (int c = 1; c <= 10; c++) {
            bool isShip = (b[r][c] == '#' || b[r][c] == 'X');
            bool topShip = (b[r - 1][c] == '#' || b[r - 1][c] == 'X');
            bool leftShip = (b[r][c - 1] == '#' || b[r][c - 1] == 'X');
            if (isShip && !topShip && !leftShip) {
                int len = 0;
                bool alive = false;
                int dr = (b[r + 1][c] == '#' || b[r + 1][c] == 'X') ? 1 : 0;
                int dc = (dr == 0) ? 1 : 0;
                while (b[r + len * dr][c + len * dc] == '#' || b[r + len * dr][c + len * dc] == 'X') {
                    if (b[r + len * dr][c + len * dc] == '#') alive = true;
                    len++;
                }
                if (alive && len <= 4) s[len]++;
            }
        }
    }
}

void markSunk(char board[12][12], int r, int c) {
    int r1 = r, r2 = r, c1 = c, c2 = c;
    while (board[r1 - 1][c] == '#' || board[r1 - 1][c] == 'X') r1--;
    while (board[r2 + 1][c] == '#' || board[r2 + 1][c] == 'X') r2++;
    while (board[r][c1 - 1] == '#' || board[r][c1 - 1] == 'X') c1--;
    while (board[r][c2 + 1] == '#' || board[r][c2 + 1] == 'X') c2++;

    for (int i = r1; i <= r2; i++)
        for (int j = c1; j <= c2; j++)
            if (board[i][j] == '#') return;

    for (int i = r1; i <= r2; i++) {
        for (int j = c1; j <= c2; j++) {
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = i + dr, nc = j + dc;
                    if (nr >= 1 && nr <= 10 && nc >= 1 && nc <= 10 && board[nr][nc] == '.')
                        board[nr][nc] = '0';
                }
            }
        }
    }
}

int countChar(char b[12][12], char target) {
    int cnt = 0;
    for (int i = 1; i <= 10; i++)
        for (int j = 1; j <= 10; j++)
            if (b[i][j] == target) cnt++;
    return cnt;
}

void printBoards(char player[12][12], char radar[12][12], int roundNum, int pWins, int eWins) {
    system("cls");
    int s1[5];
    countShips(player, s1);
    printf("=== РАУНД %d | СЧЁТ: Вы %d : %d Соперник ===\n", roundNum, pWins, eWins);
    printf("       ВАШЕ ПОЛЕ                   ВАШИ ВЫСТРЕЛЫ\n");
    printf("   А Б В Г Д Е Ж З И К         А Б В Г Д Е Ж З И К\n");
    printf("  +---------------------+     +---------------------+\n");
    for (int i = 1; i <= 10; i++) {
        printf("%2d| ", i);
        for (int j = 1; j <= 10; j++) printf("%c ", player[i][j]);
        printf("|   %2d| ", i);
        for (int j = 1; j <= 10; j++) printf("%c ", radar[i][j]);
        printf("|\n");
    }
    printf("  +---------------------+     +---------------------+\n");
    printf("Ваши уцелевшие корабли: [1]:%d [2]:%d [3]:%d [4]:%d\n", s1[1], s1[2], s1[3], s1[4]);
    printf("Попадания в раунде: Вы %d/20 | Соперник %d/20\n", countChar(radar, 'X'), countChar(player, 'X'));
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand((unsigned int)time(NULL));

    int playerWins = 0, enemyWins = 0, roundNum = 1;
    int playAgain = 1;

    while (playAgain == 1) {
        char player[12][12], radar[12][12];
        initBoard(player);
        initBoard(radar);

        system("cls");
        printf("=== РАУНД %d | ОБЩИЙ СЧЁТ: Вы %d : %d Соперник ===\n\n", roundNum, playerWins, enemyWins);

        int choice;
        printf("Расстановка вашего флота (1x4, 2x3, 3x2, 4x1):\n");
        printf("1 - Расставить автоматически (рандом)\n");
        printf("2 - Расставить вручную\n");
        printf("Ваш выбор: ");
        scanf_s("%d", &choice);

        if (choice == 1) {
            autoPlace(player);
        }
        else {
            int fleetLeft[5] = { 0, 4, 3, 2, 1 };
            int totalShips = 10;
            for (int i = 0; i < totalShips; i++) {
                system("cls");
                printf("=== РАУНД %d | РУЧНАЯ РАССТАНОВКА ===\n", roundNum);
                printBoards(player, radar, roundNum, playerWins, enemyWins);
                int len, row, horiz;
                unsigned char colCh;
                printf("\nОсталось расставить: [1]:%d [2]:%d [3]:%d [4]:%d\n", fleetLeft[1], fleetLeft[2], fleetLeft[3], fleetLeft[4]);
                printf("Корабль %d/10 (длина 1-4, координата А1..К10, ориентация 1-гор/0-верт): ", i + 1);
                scanf_s("%d %c%d %d", &len, &colCh, 1, &row, &horiz);
                int col = getColIndex(colCh);
                if (len >= 1 && len <= 4 && fleetLeft[len] > 0 && col != -1 && canPlace(player, row, col, len, horiz)) {
                    placeShip(player, row, col, len, horiz);
                    fleetLeft[len]--;
                }
                else {
                    printf("Ошибка установки! Проверьте лимит кораблей, границы или отступ.\n");
                    system("pause");
                    i--;
                }
            }
        }

        int turn;
        printf("\nКто делает первый ход в этом раунде?\n");
        printf("1 - Вы\n");
        printf("2 - Соперник\n");
        printf("Ваш выбор: ");
        scanf_s("%d", &turn);
        if (turn != 1 && turn != 2) turn = 1;

        bool earlyExit = false;

        while (countChar(player, '#') > 0 && countChar(radar, 'X') < 20) {
            printBoards(player, radar, roundNum, playerWins, enemyWins);

            if (turn == 1) {
                unsigned char colCh;
                int row;
                printf("\n[ВАШ ХОД] Куда вы выстрелили? (например А5, или Х для выхода из раунда): ");
                scanf_s(" %c", &colCh, 1);
                if (colCh == (unsigned char)'Х' || colCh == (unsigned char)'х') {
                    earlyExit = true;
                    break;
                }
                scanf_s("%d", &row);
                int col = getColIndex(colCh);

                if (row < 1 || row > 10 || col == -1 || radar[row][col] != '.') {
                    printf("Некорректные координаты или вы уже стреляли сюда!\n");
                    system("pause");
                    continue;
                }

                int res;
                printf("Что ответил соперник? (0 - Мимо, 1 - Попал/Ранил, 2 - Убил/Потопил): ");
                scanf_s("%d", &res);

                if (res == 1) {
                    radar[row][col] = 'X';
                }
                else if (res == 2) {
                    radar[row][col] = 'X';
                    markSunk(radar, row, col);
                }
                else {
                    radar[row][col] = '0';
                    turn = 2;
                }
            }
            else {
                unsigned char colCh;
                int row;
                printf("\n[ХОД СОПЕРНИКА] Куда выстрелил соперник? (например Б3, или Х для выхода): ");
                scanf_s(" %c", &colCh, 1);
                if (colCh == (unsigned char)'Х' || colCh == (unsigned char)'х') {
                    earlyExit = true;
                    break;
                }
                scanf_s("%d", &row);
                int col = getColIndex(colCh);

                if (row >= 1 && row <= 10 && col != -1 && (player[row][col] == '.' || player[row][col] == '#')) {
                    if (player[row][col] == '#') {
                        printf("-> Соперник ПОПАЛ в ваш корабль! Он ходит снова.\n");
                        player[row][col] = 'X';
                        markSunk(player, row, col);
                        system("pause");
                    }
                    else {
                        printf("-> Соперник ПРОМАХНУЛСЯ. Переход хода к вам.\n");
                        player[row][col] = '0';
                        turn = 1;
                        system("pause");
                    }
                }
                else {
                    printf("Некорректные координаты или сюда уже стреляли! Повторите ввод.\n");
                    system("pause");
                }
            }
        }

        if (!earlyExit) {
            if (countChar(radar, 'X') == 20) playerWins++;
            else enemyWins++;
        }

        printBoards(player, radar, roundNum, playerWins, enemyWins);
        printf("\n=== ИТОГИ РАУНДА %d ===\n", roundNum);
        if (earlyExit) printf("Раунд завершён досрочно.\n");
        else if (countChar(radar, 'X') == 20) printf("ПОБЕДА! Вы потопили весь флот соперника!\n");else printf("ПОРАЖЕНИЕ! Ваш флот уничтожен.\n");
        printf("ТЕКУЩИЙ СЧЁТ МАТЧА: Вы %d : %d Соперник\n", playerWins, enemyWins);
        printf("\nСыграть следующий раунд? (1 - Да, 0 - Выйти из игры): ");
        scanf_s("%d", &playAgain);
        roundNum++;
}
system("cls");
printf("=== ИГРА ОКОНЧЕНА ===\n");
printf("Финальный счёт после %d раунд(ов): Вы %d : %d Соперник\n", roundNum - 1, playerWins, enemyWins);
return 0;
}
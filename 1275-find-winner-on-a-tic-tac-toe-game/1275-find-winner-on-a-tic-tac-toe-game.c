
char* tictactoe(int** moves, int movesSize, int* movesColSize) {
    int row[3] = {0}, col[3] = {0};
    int diag = 0, antiDiag = 0;

    for (int i = 0; i < movesSize; i++) {
        int r = moves[i][0];
        int c = moves[i][1];

        int val = (i % 2 == 0) ? 1 : -1;

        row[r] += val;
        col[c] += val;

        if (r == c)
            diag += val;

        if (r + c == 2)
            antiDiag += val;

        if (row[r] == 3 || col[c] == 3 ||
            diag == 3 || antiDiag == 3)
            return "A";

        if (row[r] == -3 || col[c] == -3 ||
            diag == -3 || antiDiag == -3)
            return "B";
    }

    return (movesSize == 9) ? "Draw" : "Pending";
}

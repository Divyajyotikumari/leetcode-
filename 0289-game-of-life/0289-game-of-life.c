void gameOfLife(int** board, int boardSize, int* boardColSize) {
    int rows = boardSize;
    int cols = boardColSize[0];

    // Pass 1: Compute next state and store it in the 2nd bit (bit 1)
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int liveNeighbors = 0;

            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) {
                        continue;
                    }
                    int nr = r + dr;
                    int nc = c + dc;
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                        liveNeighbors += (board[nr][nc] & 1);
                    }
                }
            }

            // Current state is live (bit 0 == 1)
            if (board[r][c] == 1) {
                if (liveNeighbors == 2 || liveNeighbors == 3) {
                    board[r][c] |= 2; // Stays live in next generation (binary 11)
                }
            } else {
                // Current state is dead (bit 0 == 0)
                if (liveNeighbors == 3) {
                    board[r][c] |= 2; // Becomes live in next generation (binary 10)
                }
            }
        }
    }

    // Pass 2: Shift right by 1 to make the next state the current state
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            board[r][c] >>= 1;
        }
    }
}

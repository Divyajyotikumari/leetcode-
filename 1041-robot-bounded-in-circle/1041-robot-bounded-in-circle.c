
bool isRobotBounded(char* instructions) {
    int x = 0, y = 0;
    int dir = 0; // 0 = North, 1 = East, 2 = South, 3 = West

    for (int i = 0; instructions[i] != '\0'; i++) {
        if (instructions[i] == 'G') {
            if (dir == 0) y++;
            else if (dir == 1) x++;
            else if (dir == 2) y--;
            else if (dir == 3) x--;
        }
        else if (instructions[i] == 'L') {
            dir = (dir + 3) % 4;
        }
        else if (instructions[i] == 'R') {
            dir = (dir + 1) % 4;
        }
    }

    return (x == 0 && y == 0) || dir != 0;
}

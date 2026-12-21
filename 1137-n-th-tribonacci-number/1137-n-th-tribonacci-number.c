int tribonacci(int n) {
    if (n == 0) {
        return 0;
    }
    if (n == 1 || n == 2) {
        return 1;
    }

    int t0 = 0; // T_0
    int t1 = 1; // T_1
    int t2 = 1; // T_2

    for (int i = 3; i <= n; i++) {
        int next = t0 + t1 + t2;
        t0 = t1;
        t1 = t2;
        t2 = next;
    }

    return t2;
}

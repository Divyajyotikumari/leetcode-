int maxProfit(int* prices, int pricesSize, int fee) {
    if (pricesSize == 0) {
        return 0;
    }

    int hold = -prices[0]; // max profit while holding a stock
    int cash = 0;          // max profit while not holding a stock

    for (int i = 1; i < pricesSize; i++) {
        int newCash = (cash > hold + prices[i] - fee) ? cash : (hold + prices[i] - fee);
        int newHold = (hold > cash - prices[i]) ? hold : (cash - prices[i]);
        cash = newCash;
        hold = newHold;
    }

    return cash;
}

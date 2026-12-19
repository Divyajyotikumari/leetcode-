
int pairSum(struct ListNode* head) {
    struct ListNode *slow = head, *fast = head;

    // Step 1: Find the middle of the linked list
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    // Step 2: Reverse the second half
    struct ListNode *prev = NULL;
    struct ListNode *curr = slow;

    while (curr != NULL) {
        struct ListNode *nextNode = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nextNode;
    }

    // Step 3: Calculate maximum twin sum
    int maxSum = 0;
    struct ListNode *first = head;
    struct ListNode *second = prev;

    while (second != NULL) {
        int sum = first->val + second->val;

        if (sum > maxSum) {
            maxSum = sum;
        }

        first = first->next;
        second = second->next;
    }

    return maxSum;
}

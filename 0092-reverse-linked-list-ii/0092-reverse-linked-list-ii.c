struct ListNode* reverseBetween(struct ListNode* head, int left, int right) {
    if (head == NULL || left == right)
        return head;

    struct ListNode dummy;
    dummy.next = head;

    struct ListNode* prev = &dummy;

    // Move to the node before the left position
    for (int i = 1; i < left; i++) {
        prev = prev->next;
    }

    struct ListNode* curr = prev->next;

    // Reverse the sublist
    for (int i = 0; i < right - left; i++) {
        struct ListNode* nextNode = curr->next;
        curr->next = nextNode->next;
        nextNode->next = prev->next;
        prev->next = nextNode;
    }

    return dummy.next;
}
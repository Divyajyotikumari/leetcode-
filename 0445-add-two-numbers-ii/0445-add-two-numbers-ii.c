struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
    int a[100], b[100];
    int i = 0, j = 0, carry = 0;

    while (l1 != NULL) {
        a[i++] = l1->val;
        l1 = l1->next;
    }

    while (l2 != NULL) {
        b[j++] = l2->val;
        l2 = l2->next;
    }

    struct ListNode* head = NULL;

    while (i > 0 || j > 0 || carry > 0) {
        int sum = carry;

        if (i > 0)
            sum += a[--i];

        if (j > 0)
            sum += b[--j];

        carry = sum / 10;

        struct ListNode* newNode = malloc(sizeof(struct ListNode));
        newNode->val = sum % 10;
        newNode->next = head;

        head = newNode;
    }

    return head;
}
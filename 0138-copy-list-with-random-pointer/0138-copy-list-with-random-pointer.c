struct Node* copyRandomList(struct Node* head) {
    if (head == NULL) {
        return NULL;
    }

    struct Node *curr = head;

    // Step 1: Create copied nodes and insert them
    // between original nodes
    while (curr != NULL) {
        struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));

        newNode->val = curr->val;
        newNode->next = curr->next;
        newNode->random = NULL;

        curr->next = newNode;
        curr = newNode->next;
    }

    // Step 2: Assign random pointers
    curr = head;

    while (curr != NULL) {
        if (curr->random != NULL) {
            curr->next->random = curr->random->next;
        }

        curr = curr->next->next;
    }

    // Step 3: Separate original and copied lists
    curr = head;
    struct Node* copyHead = head->next;

    while (curr != NULL) {
        struct Node* copy = curr->next;

        curr->next = copy->next;

        if (copy->next != NULL) {
            copy->next = copy->next->next;
        }

        curr = curr->next;
    }

    return copyHead;
}
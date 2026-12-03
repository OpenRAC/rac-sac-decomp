/* Unlink the node and update the list endpoints when necessary. */

struct ApeLListNode {
    struct ApeLListNode *next;
    struct ApeLListNode *previous;
};

struct ApeLList {
    struct ApeLListNode *first;
    struct ApeLListNode *last;
    unsigned int count;
};

void Remove__8ApeLListP12ApeLListNode(struct ApeLList *list, struct ApeLListNode *node)
{
    if (!node->previous)
        list->first = node->next;
    else
        node->previous->next = node->next;
    if (!node->next)
        list->last = node->previous;
    else
        node->next->previous = node->previous;
    --list->count;
}

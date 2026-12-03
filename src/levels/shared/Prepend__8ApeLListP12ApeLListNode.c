/* Insert the node before the head of the list. */

struct ApeLListNode {
    struct ApeLListNode *next;
    struct ApeLListNode *previous;
};

struct ApeLList {
    struct ApeLListNode *first;
    struct ApeLListNode *last;
    unsigned int count;
};

void Prepend__8ApeLListP12ApeLListNode(struct ApeLList *list, struct ApeLListNode *node)
{
    struct ApeLListNode *first = list->first;

    node->previous = 0;
    node->next = first;
    list->first = node;
    if (!list->last)
        list->last = node;
    if (node->next)
        node->next->previous = node;
    ++list->count;
}

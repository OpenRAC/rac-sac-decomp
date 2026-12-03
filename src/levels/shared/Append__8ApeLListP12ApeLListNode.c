/* Insert the node after the tail of the list. */

struct ApeLListNode {
    struct ApeLListNode *next;
    struct ApeLListNode *previous;
};

struct ApeLList {
    struct ApeLListNode *first;
    struct ApeLListNode *last;
    unsigned int count;
};

void Append__8ApeLListP12ApeLListNode(struct ApeLList *list, struct ApeLListNode *node)
{
    struct ApeLListNode *last = list->last;

    node->next = 0;
    node->previous = last;
    list->last = node;
    if (!list->first)
        list->first = node;
    if (node->previous)
        node->previous->next = node;
    ++list->count;
}

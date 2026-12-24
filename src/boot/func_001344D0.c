/* func_001344D0 -- 84 bytes.
 *
 * A function of the boot executable at 0x001344D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks for the object in the circular list that starts at the first field of
 * the structure at D_001B7E50. When it is there, passes the arguments on to
 * func_0013A130 and returns its result, otherwise returns 37.
 */

typedef struct Node {
    struct Node *next; /* 0x00 */
} Node;

typedef struct {
    Node *head; /* 0x00 */
} System;

extern System *D_001B7E50;
extern int func_0013A130(Node *object, int *a1);

static __inline__ int IsListed(Node *object)
{
    Node *head = D_001B7E50->head;
    Node *node = head->next;

    do {
        if (node == object) return 1;
        node = node->next;
    } while (node != head);
    return 0;
}

int func_001344D0(Node *object, int *a1)
{
    if (!IsListed(object)) return 37;
    return func_0013A130(object, a1);
}

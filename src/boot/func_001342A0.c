/* func_001342A0 -- 84 bytes.
 *
 * A function of the boot executable at 0x001342A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks for the object in the circular list that starts at the first field of
 * the structure at D_001B7E50. When it is there, passes the arguments on to
 * func_00139EF0 and returns its result, otherwise returns 37.
 */

typedef struct Node {
    struct Node *next; /* 0x00 */
} Node;

typedef struct {
    Node *head; /* 0x00 */
} System;

extern System *D_001B7E50;
extern int func_00139EF0(Node *object, unsigned int a1, void *a2, void *a3, void *a4, void *a5);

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

int func_001342A0(Node *object, unsigned int a1, void *a2, void *a3, void *a4, void *a5)
{
    if (!IsListed(object)) return 37;
    return func_00139EF0(object, a1, a2, a3, a4, a5);
}

/* func_00134350 -- 84 bytes.
 *
 * A function of the boot executable at 0x00134350; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks for the object in the circular list that starts at the first field of
 * the structure at D_001B7E50. When it is there, passes the arguments on to
 * func_00139FB0, the third one turned into 0 or 1, and returns its result.
 * Otherwise returns 37.
 */

typedef struct Node {
    struct Node *next; /* 0x00 */
} Node;

typedef struct {
    Node *head; /* 0x00 */
} System;

extern System *D_001B7E50;
extern int func_00139FB0(Node *object, int a1, int a2, float x, float y);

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

int func_00134350(Node *object, int a1, int a2, float x, float y)
{
    if (!IsListed(object)) return 37;
    return func_00139FB0(object, a1, a2 != 0, x, y);
}

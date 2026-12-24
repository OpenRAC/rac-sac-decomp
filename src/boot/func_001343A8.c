/* func_001343A8 -- 120 bytes.
 *
 * A function of the boot executable at 0x001343A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks for the object in the circular list that starts at the first field of
 * the structure at D_001B7E50. When it is there, passes the arguments on to
 * func_0013A020, which fills in a local value. When that returns 0
 * and the last argument is not null, stores there whether the value is not
 * zero. Returns the result of the call, or 37 when the object is not listed.
 */

typedef struct Node {
    struct Node *next; /* 0x00 */
} Node;

typedef struct {
    Node *head; /* 0x00 */
} System;

extern System *D_001B7E50;
extern int func_0013A020(Node *object, unsigned int a1, float *a2, float *a3, int *value);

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

int func_001343A8(Node *object, unsigned int a1, float *a2, float *a3, int *out)
{
    int value;
    int result;

    if (!IsListed(object)) return 37;
    result = func_0013A020(object, a1, a2, a3, &value);
    if (result == 0 && out != 0) *out = value != 0;
    return result;
}

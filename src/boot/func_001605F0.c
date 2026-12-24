/* func_001605F0 -- 64 bytes.
 *
 * A function of the boot executable at 0x001605F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the static objects of one source file: with the flag set and the
 * priority 0xFFFF, sets up the list D_001B7E98. The unit also holds the next
 * function, func_00160620, which makes a list node empty: it links the node to
 * itself and clears its data.
 */

typedef struct Node {
    struct Node *next; /* 0x00 */
    struct Node *prev; /* 0x04 */
    void *data;        /* 0x08 */
} Node;

extern Node D_001B7E98;
extern void func_0013DA78(Node *node);

void func_001605F0(int initialize, unsigned int priority)
{
    if (priority == 0xFFFF && initialize) func_0013DA78(&D_001B7E98);
}

void func_00160620(Node *node)
{
    node->next = node;
    node->prev = node;
    node->data = 0;
}

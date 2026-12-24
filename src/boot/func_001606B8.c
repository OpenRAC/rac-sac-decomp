/* func_001606B8 -- 148 bytes.
 *
 * A function of the boot executable at 0x001606B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases every asynchronous thread of the list D_001B7E98 under the lock
 * D_001B7EA4, then destroys the lock. Returns 0.
 */

typedef struct Node {
    struct Node *next; /* 0x00 */
    struct Node *prev; /* 0x04 */
    void *data;        /* 0x08 */
} Node;

extern Node D_001B7E98;
extern void *D_001B7EA4;
extern int func_0014A1E8(void *lock);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_00160080(Node *thread);

int func_001606B8(void)
{
    Node *node, *next;

    if (D_001B7EA4) {
        func_0014A258(D_001B7EA4);
        for (node = D_001B7E98.next; node != &D_001B7E98; node = next) {
            next = node->next;
            func_00160080(node);
        }
        func_0014A2C0(D_001B7EA4);
        if (D_001B7EA4) {
            func_0014A1E8(D_001B7EA4);
            D_001B7EA4 = 0;
        }
    }
    return 0;
}

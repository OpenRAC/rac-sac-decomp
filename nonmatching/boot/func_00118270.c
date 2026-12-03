/* SCUS_976.23 0x00118270, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00118284 (40 bytes linked). Recheck accesses and
 * their order before retrying.
 */

struct Node {
    unsigned int field_00;
    unsigned int field_04;
    void *owner;
    unsigned int field_0c;
    unsigned int field_10;
    struct Node *next;
};

extern struct Node *D_00288700;

void func_00118270(void *owner, struct Node *node)
{
    struct Node *previous = D_00288700;

    node->owner = owner;
    node->next = previous;
    D_00288700 = node;
    node->field_04 = 0;
    node->field_00 = 0;
    node->field_0c = 0;
    node->field_10 = 0;
}

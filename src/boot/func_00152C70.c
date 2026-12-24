/* func_00152C70 -- 208 bytes.
 *
 * A function of the boot executable at 0x00152C70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds an entry of the list of the object by its index. With the member at
 * 0x84 set only entries whose key equals that of the object count. Returns
 * 37 for a bad index or without a destination, otherwise 0 or the error of
 * the counting method.
 */

typedef struct Node {
    struct Node *next;       /* 0x00 */
    struct Node *previous;   /* 0x04 */
    char pad_08[0x18 - 0x08];
    int field_18;
} Node;

typedef struct Table {
    char pad_00[0x110];
    short countOffset;                       /* 0x110 */
    short pad_112;
    int (*getCount)(void *self, int *count); /* 0x114 */
} Table;

typedef struct Object {
    char pad_00[0x84];
    int field_84;
    char pad_88[0x94 - 0x88];
    int field_94;
    char pad_98[0x100 - 0x98];
    Node *first;             /* 0x100 */
    Node *end;               /* 0x104 */
    char pad_108[0x130 - 0x108];
    Table *table;            /* 0x130 */
} Object;

int func_00152C70(Object *self, int index, Node **found)
{
    int count;
    int result;
    int i;
    Node *node;

    result = self->table->getCount((char *)self + self->table->countOffset, &count);
    if (result) return result;
    if (index < 0 || index >= count) return 37;
    if (!found) return 37;
    i = 0;
    for (node = self->first->next; node != self->end; node = node->next) {
        int matches = 1;

        if (self->field_84 && node->field_18 != self->field_94) matches = 0;
        if (matches) {
            if (i >= index) {
                *found = node;
                break;
            }
            i++;
        }
    }
    return 0;
}

/* func_00152BF0 -- 128 bytes.
 *
 * A function of the boot executable at 0x00152BF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Counts the entries of the list of the object. With the member at 0x84 set
 * only those whose key equals that of the object are counted. Returns 37
 * without a destination, otherwise 0.
 */

typedef struct Node {
    struct Node *next;       /* 0x00 */
    struct Node *previous;   /* 0x04 */
    char pad_08[0x18 - 0x08];
    int field_18;
} Node;

typedef struct Object {
    char pad_00[0x84];
    int field_84;
    char pad_88[0x94 - 0x88];
    int field_94;
    char pad_98[0xFC - 0x98];
    int count;               /* 0xFC */
    Node *first;             /* 0x100 */
    Node *end;               /* 0x104 */
} Object;

int func_00152BF0(Object *self, int *count)
{
    Node *node;

    if (!count) return 37;
    if (self->field_84) {
        *count = 0;
        if (self->first) {
            for (node = self->first->next; node != self->end; node = node->next) {
                if (node->field_18 == self->field_94) (*count)++;
            }
        }
    } else {
        *count = self->count;
    }
    return 0;
}

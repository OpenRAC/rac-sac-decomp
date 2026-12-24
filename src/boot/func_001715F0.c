/* func_001715F0 -- 152 bytes.
 *
 * A function of the boot executable at 0x001715F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets flag 0x10 and clears 0x20 in the object's entry of the shared table when
 * the second argument is set, or the other way round, then passes both arguments
 * to func_00172830 and returns its result. The entries are read and written
 * without assuming alignment.
 */

struct __attribute__((packed)) Node {
    int unk_00;
    unsigned int flags;                 /* 0x04 */
    char pad_08[0x1C];
    int field_24;                       /* 0x24 */
    unsigned int field_28;              /* 0x28 */
    int unk_2C;
};

struct Table {
    char pad_000[0x2C4];
    unsigned int position[64];          /* 0x2C4 */
    struct Node nodes[64];              /* 0x3C4 */
};

struct Voice {
    char pad_00[0x24];
    int index;                          /* 0x24 */
    char pad_28[0x28];
    struct Table *table;                /* 0x50 */
};

extern int func_00172830(struct Voice *self, int paused);

int func_001715F0(struct Voice *self, int paused)
{
    struct Node *node = &self->table->nodes[self->index];

    if (paused) {
        node->flags &= ~0x20;
        node->flags |= 0x10;
    } else {
        node->flags &= ~0x10;
        node->flags |= 0x20;
    }
    return func_00172830(self, paused);
}

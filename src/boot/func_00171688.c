/* func_00171688 -- 148 bytes.
 *
 * A function of the boot executable at 0x00171688; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the mode of the object with func_00172418, then writes field +0x24 of
 * its entry in the shared table: 0 for the mode bit 1, 1 for the bits 2 and 4.
 * Returns the error of the call, or 0. The original tests the three bits
 * together first, then each one, and bits 2 and 4 store the same value.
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

extern int func_00172418(struct Voice *self, unsigned int mode);

int func_00171688(struct Voice *self, unsigned int mode)
{
    struct Node *node = &self->table->nodes[self->index];
    int result = func_00172418(self, mode);

    if (result)
        return result;
    if (mode & 7) {
        if (mode & 1)
            node->field_24 = 0;
        else if (mode & 2)
            node->field_24 = 1;
        else if (mode & 4)
            node->field_24 = 1;
    }
    return 0;
}

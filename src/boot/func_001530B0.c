/* func_001530B0 -- 156 bytes.
 *
 * A function of the boot executable at 0x001530B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Numbers the entries of the object: each entry gets its own index. Always
 * returns 0.
 */

typedef struct Entry {
    char pad_00[0x1C];
    int index;                               /* 0x1C */
} Entry;

typedef struct Table {
    char pad_00[0x110];
    short countOffset;                       /* 0x110 */
    short pad_112;
    int (*getCount)(void *self, int *count); /* 0x114 */
    short entryOffset;                       /* 0x118 */
    short pad_11A;
    int (*getEntry)(void *self, int index, Entry **entry);   /* 0x11C */
} Table;

typedef struct Object {
    char pad_00[0x130];
    Table *table;                            /* 0x130 */
} Object;

int func_001530B0(Object *self)
{
    int count = 0;
    Entry *entry;
    int i;

    if (self->table->getCount((char *)self + self->table->countOffset, &count) == 0) {
        for (i = 0; i < count; i++) {
            if (self->table->getEntry((char *)self + self->table->entryOffset, i, &entry) == 0) {
                entry->index = i;
            }
        }
    }
    return 0;
}

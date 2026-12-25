/* func_001579C0 -- 348 bytes.
 *
 * A function of the boot executable at 0x001579C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rebuilds the list of entry pointers sorted by rising field_10. Entries of
 * kind 3 and entries whose field_18 is zero are left out, and so are, in mode
 * 3, entries of kind 2. An entry's kind marks its slot as used once it is in
 * the list.
 */

extern void *func_001848AC(void *dst, int value, unsigned int size);

typedef struct Entry {
    int kind;               /* 0x00 */
    char pad_04[0x0C];
    int field_10;           /* 0x10 */
    char pad_14[0x04];
    int field_18;           /* 0x18 */
} Entry;                    /* 0x1C */

typedef struct System {
    char pad_000[0x508];
    int entryCount;         /* 0x508 */
    char pad_50C[0x478];
    int mode;               /* 0x984 */
    Entry entries[8];       /* 0x988 */
    Entry *sorted[8];       /* 0xA68 */
} System;

int func_001579C0(System *self)
{
    int used[8];
    int count;
    int i;
    int j;

    if (self->mode == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        self->sorted[i] = 0;
    }
    func_001848AC(used, 0, sizeof(used));

    count = self->entryCount;
    if (self->mode == 3 || self->mode == 7) {
        count = 6;
    }

    for (i = 0; i < count; i++) {
        int lowest = 361;

        for (j = 0; j < count; j++) {
            if (self->entries[j].kind == 3 || self->entries[j].field_18 == 0) {
                continue;
            }
            if (self->mode == 3 && self->entries[j].kind == 2) {
                continue;
            }
            if (self->entries[j].field_10 < lowest && used[j] == 0) {
                lowest = self->entries[j].field_10;
                self->sorted[i] = &self->entries[j];
            }
        }
        if (self->sorted[i] != 0) {
            used[self->sorted[i]->kind] = 1;
        }
    }
    return 0;
}

/* func_0015BDF0 -- 100 bytes.
 *
 * A function of the boot executable at 0x0015BDF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads up to three values of one of the eight 28-byte entries at offset
 * 0x98C of the object. Each destination may be null. Returns 37 for an index
 * out of range, otherwise 0.
 */

typedef struct Entry {
    float field_00;
    int unk_04;
    float field_08;
    int unk_0C[2];
    int field_14;
    int unk_18;
} Entry;

typedef struct System {
    char pad_000[0x98C];
    Entry entries[8];
} System;

int func_0015BDF0(System *self, unsigned int index, float *first, float *second, int *third)
{
    if (index >= 8) return 37;
    if (first) *first = self->entries[index].field_00;
    if (second) *second = self->entries[index].field_08;
    if (third) *third = self->entries[index].field_14;
    return 0;
}

/* func_0015BE78 -- 188 bytes.
 *
 * A function of the boot executable at 0x0015BE78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies up to four vectors of one of the four 116-byte entries at offset
 * 0x528 of the object. Each destination may be null. Returns 37 for an index
 * out of range, otherwise 0.
 */

typedef struct Vector {
    float x, y, z;
} Vector;

typedef struct Entry {
    Vector field_00;
    Vector unk_0C;
    Vector field_18;
    Vector unk_24;
    Vector field_30;
    Vector unk_3C;
    Vector field_48;
    char pad_54[0x20];
} Entry;

typedef struct System {
    char pad_000[0x528];
    Entry entries[4];
} System;

int func_0015BE78(System *self, unsigned int index, Vector *first, Vector *second, Vector *third, Vector *fourth)
{
    if (index >= 4) return 37;
    if (first) *first = self->entries[index].field_00;
    if (second) *second = self->entries[index].field_18;
    if (third) *third = self->entries[index].field_48;
    if (fourth) *fourth = self->entries[index].field_30;
    return 0;
}

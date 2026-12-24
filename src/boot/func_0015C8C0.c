/* func_0015C8C0 -- 64 bytes.
 *
 * A function of the boot executable at 0x0015C8C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the address of one of the 116-byte entries at offset 0x528 of the
 * object through result. Returns 37 without a place for the result or for an
 * index out of range, otherwise 0.
 */

typedef struct Entry {
    char pad_00[0x74];
} Entry;

typedef struct System {
    char pad_000[0x528];
    Entry entries[4];
    int entryCount;
} System;

int func_0015C8C0(System *self, int index, Entry **result)
{
    if (!result || index < 0 || index >= self->entryCount) return 37;
    *result = &self->entries[index];
    return 0;
}

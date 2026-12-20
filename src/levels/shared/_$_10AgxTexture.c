/* _$_10AgxTexture -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the AGX texture: releases each of the five PS2 memory slots
 * that are in use, then frees the object itself when the delete flag bit 0 is
 * set.
 */

struct AgxTextureSlot {
    void *data;                  /* 0x00 */
    unsigned char pad_04[8];     /* 0x04 */
    int state;                   /* 0x0C; negative when the slot is unused */
};

extern void apePs2MemFree__FPv10ApeMemPool(void *data, int pool);
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_10AgxTexture(void *self, int flags)
{
    struct AgxTextureSlot *slot;
    unsigned int i;

    slot = (struct AgxTextureSlot *)((unsigned char *)self + 0x20);
    for (i = 0; i < 5; i++) {
        if (slot->state >= 0) {
            apePs2MemFree__FPv10ApeMemPool(slot->data, 0);
        }
        slot++;
    }
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}

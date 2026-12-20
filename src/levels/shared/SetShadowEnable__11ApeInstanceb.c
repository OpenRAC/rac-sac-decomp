/* SetShadowEnable__11ApeInstanceb -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets or clears the shadow-enable flag (bit 49) in the 64-bit flags word at +0x130.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_03C0E8.c.
 */

typedef struct ApeInstance {
    unsigned char pad_00[0x130];
    unsigned long long flags;   /* 0x130 */
} ApeInstance;

void SetShadowEnable__11ApeInstanceb(ApeInstance *self, unsigned int enabled)
{
    unsigned long long mask = ~(1ULL << 49);

    self->flags = (self->flags & mask) | (((unsigned long long)(enabled & 1ULL)) << 49);
}

/* SetLockedPvsRegion__11ApeInstanceUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the PVS region of the instance and marks it as locked.
 */

typedef struct ApeInstance {
    unsigned char pad_00[0xA0];
    unsigned long long flags_0A0;           /* 0xA0 */
    unsigned char pad_A8[0x138 - 0xA8];
    unsigned int lockedPvsRegion;            /* 0x138 */
} ApeInstance;

void SetLockedPvsRegion__11ApeInstanceUi(ApeInstance *self, unsigned int value)
{
    self->lockedPvsRegion = value;
    self->flags_0A0 |= 1ULL << 49;
}

/* SetLockedLightSet__11ApeInstanceUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the light set of the instance and marks it as locked.
 */

typedef struct ApeInstance {
    unsigned char pad_00[0xA0];
    unsigned long long flags_0A0;           /* 0xA0 */
    unsigned char pad_A8[0x13C - 0xA8];
    unsigned int lockedLightSet;            /* 0x13C */
} ApeInstance;

void SetLockedLightSet__11ApeInstanceUi(ApeInstance *self, unsigned int value)
{
    self->lockedLightSet = value;
    self->flags_0A0 |= 1ULL << 50;
}

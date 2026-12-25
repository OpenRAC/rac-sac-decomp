/* UpdateExternalData__19ApeAnimChannelScale -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a changed key to the scale the channel drives.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct ApeAnimChannelScale {
    char pad_00[0xC];
    unsigned char dirty;    /* 0x0C */
    char pad_0D[0x23];
    u128 key;               /* 0x30 */
    u128 defaultKey;        /* 0x40 */
    u128 *target;           /* 0x50 */
} ApeAnimChannelScale;

void UpdateExternalData__19ApeAnimChannelScale(ApeAnimChannelScale *self)
{
    if (self->dirty) {
        *self->target = self->key;
        self->dirty = 0;
    }
}

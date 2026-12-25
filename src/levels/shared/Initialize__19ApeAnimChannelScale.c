/* Initialize__19ApeAnimChannelScale -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the channel's key to a scale of one and marks it dirty.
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

extern const u128 _10AVec3Const$ONE;

static __inline__ void SetKey(ApeAnimChannelScale *self, const u128 *key)
{
    self->key = *key;
    self->dirty = 1;
}

void Initialize__19ApeAnimChannelScale(ApeAnimChannelScale *self)
{
    SetKey(self, &_10AVec3Const$ONE);
}
